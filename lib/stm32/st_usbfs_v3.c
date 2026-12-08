/*
 * This file is part of the libopencm3 project.
 *
 * Copyright (C) 2026 David Cureton
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * USB device driver for the STM32 USB DRD full-speed block (STM32H5 and
 * others), see st_usbfs_v3.h. Structured like the st_usbfs_v1/v2 drivers,
 * with 32-bit register and packet memory access.
 */

#include <string.h>
#include <libopencm3/cm3/common.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/st_usbfs.h>
#include <libopencm3/usb/usbd.h>
#include <libopencm3/usb/bos.h>
#include "../usb/usb_private.h"

#define EP_COUNT 8U
/* Buffer descriptor table: 8 endpoints x 2 words. */
#define USBD_PM_TOP 0x40U

static struct _usbd_device st_usbfs_v3_dev;
static uint8_t force_nak[EP_COUNT];

/*
 * Bits written back on every CHEPnR write: the read/write fields as read,
 * and 1 in the write-0-to-clear flags so they're left alone. Toggle fields
 * are written as 0 (unchanged) unless being changed.
 */
#define CHEP_RW (USB_CHEP_ADDR | USB_CHEP_KIND | USB_CHEP_UTYPE | \
		 USB_CHEP_DEVADDR | USB_CHEP_LSEP)
#define CHEP_W0C (USB_CHEP_VTRX | USB_CHEP_VTTX | USB_CHEP_NAK | \
		  USB_CHEP_ERRTX | USB_CHEP_ERRRX)

static inline uint32_t chep_keep(uint32_t reg)
{
	return (reg & CHEP_RW) | CHEP_W0C;
}

static void chep_set_tx_stat(uint8_t ep, uint32_t stat)
{
	uint32_t reg = USB_CHEP_REG(ep);
	USB_CHEP_REG(ep) = chep_keep(reg) | ((reg ^ stat) & USB_CHEP_TX_STAT);
}

static void chep_set_rx_stat(uint8_t ep, uint32_t stat)
{
	uint32_t reg = USB_CHEP_REG(ep);
	USB_CHEP_REG(ep) = chep_keep(reg) | ((reg ^ stat) & USB_CHEP_RX_STAT);
}

static void chep_clr_tx_dtog(uint8_t ep)
{
	uint32_t reg = USB_CHEP_REG(ep);
	USB_CHEP_REG(ep) = chep_keep(reg) | (reg & USB_CHEP_DTOG_TX);
}

static void chep_clr_rx_dtog(uint8_t ep)
{
	uint32_t reg = USB_CHEP_REG(ep);
	USB_CHEP_REG(ep) = chep_keep(reg) | (reg & USB_CHEP_DTOG_RX);
}

static void chep_clr_vtrx(uint8_t ep)
{
	USB_CHEP_REG(ep) = chep_keep(USB_CHEP_REG(ep)) & ~USB_CHEP_VTRX;
}

static void chep_clr_vttx(uint8_t ep)
{
	USB_CHEP_REG(ep) = chep_keep(USB_CHEP_REG(ep)) & ~USB_CHEP_VTTX;
}

static void copy_to_pm(uint16_t offset, const uint8_t *buf, uint16_t len)
{
	volatile uint32_t *pm = &MMIO32(USB_PMA_BASE + offset);

	while (len >= 4) {
		uint32_t word;
		memcpy(&word, buf, 4);
		*pm++ = word;
		buf += 4;
		len -= 4;
	}
	if (len) {
		uint32_t word = 0;
		memcpy(&word, buf, len);
		*pm = word;
	}
}

static void copy_from_pm(uint8_t *buf, uint16_t offset, uint16_t len)
{
	const volatile uint32_t *pm = &MMIO32(USB_PMA_BASE + offset);

	while (len >= 4) {
		uint32_t word = *pm++;
		memcpy(buf, &word, 4);
		buf += 4;
		len -= 4;
	}
	if (len) {
		uint32_t word = *pm;
		memcpy(buf, &word, len);
	}
}

static usbd_device *st_usbfs_v3_usbd_init(void)
{
	rcc_periph_clock_enable(RCC_USB);

	/* Leave power down, wait t_STARTUP (1 us), then release the reset. */
	USB_CNTR_REG = USB_CNTR_USBRST | USB_CNTR_PDWN;
	USB_CNTR_REG = USB_CNTR_USBRST;
	for (unsigned i = 0; i < 1000; i++) {
		__asm__ volatile ("nop");
	}
	USB_CNTR_REG = 0;
	USB_ISTR_REG = 0;

	/* Enable RESET, SUSPEND, RESUME and CTR interrupts. */
	USB_CNTR_REG = USB_CNTR_RESETM | USB_CNTR_CTRM | USB_CNTR_SUSPM |
		       USB_CNTR_WKUPM;
	USB_BCDR_REG |= USB_BCDR_DPPU;
	return &st_usbfs_v3_dev;
}

static void st_usbfs_v3_set_address(usbd_device *dev, uint8_t addr)
{
	(void)dev;
	USB_DADDR_REG = (addr & USB_DADDR_ADDR) | USB_DADDR_EF;
}

/* Set the receive buffer size for an endpoint, returning the real size. */
static uint16_t set_ep_rx_bufsize(uint8_t ep, uint32_t size)
{
	uint32_t blocks;
	uint16_t realsize;

	/*
	 * NUM_BLOCK counts 2-byte blocks (BLSIZE=0) for up to 62 bytes,
	 * 32-byte blocks less one (BLSIZE=1) above that.
	 */
	if (size > 62) {
		blocks = ((size - 1) >> 5) & 0x1F;
		realsize = (blocks + 1) << 5;
		blocks |= 0x20;
	} else {
		blocks = (size + 1) >> 1;
		realsize = blocks << 1;
	}
	USB_RXBD(ep) = (USB_RXBD(ep) & USB_BD_ADDR_MASK) |
		       (blocks << USB_BD_NUM_BLOCK_SHIFT);
	return realsize;
}

static void st_usbfs_v3_ep_setup(usbd_device *dev, uint8_t addr, uint8_t type,
				 uint16_t max_size, usbd_endpoint_callback callback)
{
	static const uint32_t typelookup[] = {
		[USB_ENDPOINT_ATTR_CONTROL] = USB_CHEP_UTYPE_CONTROL,
		[USB_ENDPOINT_ATTR_ISOCHRONOUS] = USB_CHEP_UTYPE_ISO,
		[USB_ENDPOINT_ATTR_BULK] = USB_CHEP_UTYPE_BULK,
		[USB_ENDPOINT_ATTR_INTERRUPT] = USB_CHEP_UTYPE_INTERRUPT,
	};
	const uint8_t dir = addr & 0x80;
	addr &= 0x7f;

	uint32_t reg = USB_CHEP_REG(addr);
	USB_CHEP_REG(addr) = (chep_keep(reg) &
			      ~(USB_CHEP_ADDR | USB_CHEP_UTYPE | USB_CHEP_KIND)) |
			     addr | typelookup[type];

	/* Packet memory buffers must be word aligned. */
	dev->pm_top = (dev->pm_top + 3U) & ~3U;

	if (dir || (addr == 0)) {
		USB_TXBD(addr) = dev->pm_top;
		if (callback) {
			dev->user_callback_ctr[addr][USB_TRANSACTION_IN] = callback;
		}
		chep_clr_tx_dtog(addr);
		chep_set_tx_stat(addr, USB_CHEP_TX_STAT_NAK);
		dev->pm_top += (max_size + 3U) & ~3U;
	}

	if (!dir) {
		USB_RXBD(addr) = dev->pm_top;
		uint16_t realsize = set_ep_rx_bufsize(addr, max_size);
		if (callback) {
			dev->user_callback_ctr[addr][USB_TRANSACTION_OUT] = callback;
		}
		chep_clr_rx_dtog(addr);
		chep_set_rx_stat(addr, USB_CHEP_RX_STAT_VALID);
		dev->pm_top += (realsize + 3U) & ~3U;
	}
}

static void st_usbfs_v3_endpoints_reset(usbd_device *dev)
{
	for (uint8_t i = 1; i < EP_COUNT; i++) {
		chep_set_tx_stat(i, USB_CHEP_TX_STAT_DISABLED);
		chep_set_rx_stat(i, USB_CHEP_RX_STAT_DISABLED);
	}
	dev->pm_top = USBD_PM_TOP + (2 * dev->desc->bMaxPacketSize0);
}

static void st_usbfs_v3_ep_stall_set(usbd_device *dev, uint8_t addr,
				     uint8_t stall)
{
	(void)dev;
	if (addr == 0) {
		chep_set_tx_stat(0, stall ? USB_CHEP_TX_STAT_STALL :
					     USB_CHEP_TX_STAT_NAK);
	}

	if (addr & 0x80) {
		addr &= 0x7f;
		chep_set_tx_stat(addr, stall ? USB_CHEP_TX_STAT_STALL :
						USB_CHEP_TX_STAT_NAK);
		/* Reset to DATA0 when clearing a stall. */
		if (!stall) {
			chep_clr_tx_dtog(addr);
		}
	} else {
		if (!stall) {
			chep_clr_rx_dtog(addr);
		}
		chep_set_rx_stat(addr, stall ? USB_CHEP_RX_STAT_STALL :
						USB_CHEP_RX_STAT_VALID);
	}
}

static uint8_t st_usbfs_v3_ep_stall_get(usbd_device *dev, uint8_t addr)
{
	(void)dev;
	if (addr & 0x80) {
		return (USB_CHEP_REG(addr & 0x7f) & USB_CHEP_TX_STAT) ==
		       USB_CHEP_TX_STAT_STALL;
	}
	return (USB_CHEP_REG(addr) & USB_CHEP_RX_STAT) == USB_CHEP_RX_STAT_STALL;
}

static void st_usbfs_v3_ep_nak_set(usbd_device *dev, uint8_t addr, uint8_t nak)
{
	(void)dev;
	/* Forcing NAK only makes sense for OUT endpoints. */
	if (addr & 0x80) {
		return;
	}

	force_nak[addr] = nak;
	chep_set_rx_stat(addr, nak ? USB_CHEP_RX_STAT_NAK : USB_CHEP_RX_STAT_VALID);
}

static uint16_t st_usbfs_v3_ep_write_packet(usbd_device *dev, uint8_t addr,
					    const void *buf, uint16_t len)
{
	(void)dev;
	addr &= 0x7f;

	if ((USB_CHEP_REG(addr) & USB_CHEP_TX_STAT) == USB_CHEP_TX_STAT_VALID) {
		return 0;
	}

	const uint16_t offset = USB_TXBD(addr) & USB_BD_ADDR_MASK;
	copy_to_pm(offset, buf, len);
	USB_TXBD(addr) = offset | ((uint32_t)len << USB_BD_COUNT_SHIFT);
	chep_set_tx_stat(addr, USB_CHEP_TX_STAT_VALID);
	return len;
}

static uint16_t st_usbfs_v3_ep_read_packet(usbd_device *dev, uint8_t addr,
					   void *buf, uint16_t len)
{
	(void)dev;
	if ((USB_CHEP_REG(addr) & USB_CHEP_RX_STAT) == USB_CHEP_RX_STAT_VALID) {
		return 0;
	}

	const uint32_t bd = USB_RXBD(addr);
	const uint16_t count = (bd >> USB_BD_COUNT_SHIFT) & USB_BD_COUNT_MASK;
	if (len > count) {
		len = count;
	}
	copy_from_pm(buf, bd & USB_BD_ADDR_MASK, len);
	chep_clr_vtrx(addr);

	if (!force_nak[addr]) {
		chep_set_rx_stat(addr, USB_CHEP_RX_STAT_VALID);
	}
	return len;
}

static void st_usbfs_v3_poll(usbd_device *dev)
{
	const uint32_t istr = USB_ISTR_REG;

	if (istr & USB_ISTR_RESET) {
		USB_ISTR_REG = ~USB_ISTR_RESET;
		memset(force_nak, 0, sizeof(force_nak));
		dev->pm_top = USBD_PM_TOP;
		_usbd_reset(dev);
		return;
	}

	if (istr & USB_ISTR_CTR) {
		const uint8_t ep = istr & USB_ISTR_EP_ID;
		uint8_t type;

		if (istr & USB_ISTR_DIR) {
			/* OUT or SETUP? */
			if (USB_CHEP_REG(ep) & USB_CHEP_SETUP) {
				type = USB_TRANSACTION_SETUP;
				st_usbfs_v3_ep_read_packet(dev, ep,
							   &dev->control_state.req, 8);
			} else {
				type = USB_TRANSACTION_OUT;
			}
		} else {
			type = USB_TRANSACTION_IN;
			chep_clr_vttx(ep);
		}

		if (dev->user_callback_ctr[ep][type]) {
			dev->user_callback_ctr[ep][type](dev, ep);
		} else {
			chep_clr_vtrx(ep);
		}
	}

	if (istr & USB_ISTR_SUSP) {
		USB_ISTR_REG = ~USB_ISTR_SUSP;
		if (dev->user_callback_suspend) {
			dev->user_callback_suspend();
		}
	}

	if (istr & USB_ISTR_WKUP) {
		USB_ISTR_REG = ~USB_ISTR_WKUP;
		if (dev->user_callback_resume) {
			dev->user_callback_resume();
		}
	}

	if (istr & USB_ISTR_SOF) {
		USB_ISTR_REG = ~USB_ISTR_SOF;
		if (dev->user_callback_sof) {
			dev->user_callback_sof();
		}
	}

	if (dev->user_callback_sof) {
		USB_CNTR_REG |= USB_CNTR_SOFM;
	} else {
		USB_CNTR_REG &= ~USB_CNTR_SOFM;
	}
}

static void st_usbfs_v3_disconnect(usbd_device *dev, bool disconnected)
{
	(void)dev;
	if (disconnected) {
		USB_BCDR_REG &= ~USB_BCDR_DPPU;
	} else {
		USB_BCDR_REG |= USB_BCDR_DPPU;
	}
}

const struct _usbd_driver st_usbfs_v3_usb_driver = {
	.init = st_usbfs_v3_usbd_init,
	.set_address = st_usbfs_v3_set_address,
	.ep_setup = st_usbfs_v3_ep_setup,
	.ep_reset = st_usbfs_v3_endpoints_reset,
	.ep_stall_set = st_usbfs_v3_ep_stall_set,
	.ep_stall_get = st_usbfs_v3_ep_stall_get,
	.ep_nak_set = st_usbfs_v3_ep_nak_set,
	.ep_write_packet = st_usbfs_v3_ep_write_packet,
	.ep_read_packet = st_usbfs_v3_ep_read_packet,
	.poll = st_usbfs_v3_poll,
	.disconnect = st_usbfs_v3_disconnect,
};
