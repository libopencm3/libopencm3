/** @addtogroup rcc_file RCC peripheral API
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 STM32H5xx Reset and Clock Control</b>
 *
 * LGPL License Terms @ref lgpl_license
 */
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

/**@{*/

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/pwr.h>
#include <libopencm3/stm32/flash.h>

/* After reset: HSI / 2 = 32 MHz, no prescalers. */
uint32_t rcc_ahb_frequency = RCC_HSI_FREQUENCY / 2;
uint32_t rcc_apb1_frequency = RCC_HSI_FREQUENCY / 2;
uint32_t rcc_apb2_frequency = RCC_HSI_FREQUENCY / 2;
uint32_t rcc_apb3_frequency = RCC_HSI_FREQUENCY / 2;

const struct rcc_clock_config rcc_hsi_64mhz_250mhz = {
	/* HSI 64 MHz / 16 = 4 MHz * 125 = 500 MHz VCO / 2 = 250 MHz */
	.sysclock_source = RCC_PLL1,
	.hsi_div = RCC_CR_HSIDIV_DIV1,
	.pll1 = {
		.pll_source = RCC_PLLCFGR_PLLSRC_HSI,
		.divm = 16,
		.divn = 125,
		.divp = 2,
	},
	.hpre = RCC_CFGR2_HPRE_NODIV,
	.ppre1 = RCC_CFGR2_PPRE_NODIV,
	.ppre2 = RCC_CFGR2_PPRE_NODIV,
	.ppre3 = RCC_CFGR2_PPRE_NODIV,
	.voltage_scale = PWR_SCALE0,
	.flash_waitstates = 5,
	.flash_wrhighfreq = 2,
};

const struct rcc_clock_config rcc_hse_8mhz_250mhz = {
	/* HSE 8 MHz / 2 = 4 MHz * 125 = 500 MHz VCO / 2 = 250 MHz */
	.sysclock_source = RCC_PLL1,
	.hse_frequency = 8000000,
	.hsi_div = RCC_CR_HSIDIV_DIV2,
	.pll1 = {
		.pll_source = RCC_PLLCFGR_PLLSRC_HSE,
		.divm = 2,
		.divn = 125,
		.divp = 2,
	},
	.hpre = RCC_CFGR2_HPRE_NODIV,
	.ppre1 = RCC_CFGR2_PPRE_NODIV,
	.ppre2 = RCC_CFGR2_PPRE_NODIV,
	.ppre3 = RCC_CFGR2_PPRE_NODIV,
	.voltage_scale = PWR_SCALE0,
	.flash_waitstates = 5,
	.flash_wrhighfreq = 2,
};

void rcc_osc_on(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_PLL1:
		RCC_CR |= RCC_CR_PLL1ON;
		break;
	case RCC_PLL2:
		RCC_CR |= RCC_CR_PLL2ON;
		break;
	case RCC_PLL3:
		RCC_CR |= RCC_CR_PLL3ON;
		break;
	case RCC_HSE:
		RCC_CR |= RCC_CR_HSEON;
		break;
	case RCC_HSI:
		RCC_CR |= RCC_CR_HSION;
		break;
	case RCC_CSI:
		RCC_CR |= RCC_CR_CSION;
		break;
	case RCC_HSI48:
		RCC_CR |= RCC_CR_HSI48ON;
		break;
	case RCC_LSE:
		RCC_BDCR |= RCC_BDCR_LSEON;
		break;
	case RCC_LSI:
		RCC_BDCR |= RCC_BDCR_LSION;
		break;
	}
}

void rcc_osc_off(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_PLL1:
		RCC_CR &= ~RCC_CR_PLL1ON;
		break;
	case RCC_PLL2:
		RCC_CR &= ~RCC_CR_PLL2ON;
		break;
	case RCC_PLL3:
		RCC_CR &= ~RCC_CR_PLL3ON;
		break;
	case RCC_HSE:
		RCC_CR &= ~RCC_CR_HSEON;
		break;
	case RCC_HSI:
		RCC_CR &= ~RCC_CR_HSION;
		break;
	case RCC_CSI:
		RCC_CR &= ~RCC_CR_CSION;
		break;
	case RCC_HSI48:
		RCC_CR &= ~RCC_CR_HSI48ON;
		break;
	case RCC_LSE:
		RCC_BDCR &= ~RCC_BDCR_LSEON;
		break;
	case RCC_LSI:
		RCC_BDCR &= ~RCC_BDCR_LSION;
		break;
	}
}

bool rcc_is_osc_ready(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_PLL1:
		return RCC_CR & RCC_CR_PLL1RDY;
	case RCC_PLL2:
		return RCC_CR & RCC_CR_PLL2RDY;
	case RCC_PLL3:
		return RCC_CR & RCC_CR_PLL3RDY;
	case RCC_HSE:
		return RCC_CR & RCC_CR_HSERDY;
	case RCC_HSI:
		return RCC_CR & RCC_CR_HSIRDY;
	case RCC_CSI:
		return RCC_CR & RCC_CR_CSIRDY;
	case RCC_HSI48:
		return RCC_CR & RCC_CR_HSI48RDY;
	case RCC_LSE:
		return RCC_BDCR & RCC_BDCR_LSERDY;
	case RCC_LSI:
		return RCC_BDCR & RCC_BDCR_LSIRDY;
	}
	return false;
}

void rcc_wait_for_osc_ready(enum rcc_osc osc)
{
	while (!rcc_is_osc_ready(osc)) {
		continue;
	}
}

void rcc_css_enable(void)
{
	RCC_CR |= RCC_CR_HSECSSON;
}

void rcc_css_disable(void)
{
	/* HSECSSON can only be cleared by a reset. */
}

void rcc_set_hsi_div(uint32_t div)
{
	RCC_CR = (RCC_CR & ~(RCC_CR_HSIDIV_MASK << RCC_CR_HSIDIV_SHIFT)) |
		 ((div & RCC_CR_HSIDIV_MASK) << RCC_CR_HSIDIV_SHIFT);
	/* HSIDIVF goes high once the new divider is in effect. */
	while (!(RCC_CR & RCC_CR_HSIDIVF)) {
		continue;
	}
}

static uint32_t sw_value(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_CSI:
		return RCC_CFGR1_SW_CSI;
	case RCC_HSE:
		return RCC_CFGR1_SW_HSE;
	case RCC_PLL1:
		return RCC_CFGR1_SW_PLL1;
	case RCC_HSI:
	default:
		return RCC_CFGR1_SW_HSI;
	}
}

void rcc_set_sysclk_source(enum rcc_osc osc)
{
	RCC_CFGR1 = (RCC_CFGR1 & ~(RCC_CFGR1_SW_MASK << RCC_CFGR1_SW_SHIFT)) |
		    (sw_value(osc) << RCC_CFGR1_SW_SHIFT);
}

uint32_t rcc_system_clock_source(void)
{
	return (RCC_CFGR1 >> RCC_CFGR1_SWS_SHIFT) & RCC_CFGR1_SWS_MASK;
}

void rcc_wait_for_sysclk_status(enum rcc_osc osc)
{
	while (rcc_system_clock_source() != sw_value(osc)) {
		continue;
	}
}

void rcc_set_hpre(uint32_t hpre)
{
	RCC_CFGR2 = (RCC_CFGR2 & ~(RCC_CFGR2_HPRE_MASK << RCC_CFGR2_HPRE_SHIFT)) |
		    ((hpre & RCC_CFGR2_HPRE_MASK) << RCC_CFGR2_HPRE_SHIFT);
}

static void set_ppre(uint32_t shift, uint32_t ppre)
{
	RCC_CFGR2 = (RCC_CFGR2 & ~(RCC_CFGR2_PPRE_MASK << shift)) |
		    ((ppre & RCC_CFGR2_PPRE_MASK) << shift);
}

void rcc_set_ppre1(uint32_t ppre)
{
	set_ppre(RCC_CFGR2_PPRE1_SHIFT, ppre);
}

void rcc_set_ppre2(uint32_t ppre)
{
	set_ppre(RCC_CFGR2_PPRE2_SHIFT, ppre);
}

void rcc_set_ppre3(uint32_t ppre)
{
	set_ppre(RCC_CFGR2_PPRE3_SHIFT, ppre);
}

static uint32_t pll_input_frequency(uint8_t source, uint32_t hse_frequency)
{
	switch (source) {
	case RCC_PLLCFGR_PLLSRC_HSI:
		return RCC_HSI_FREQUENCY >>
		       ((RCC_CR >> RCC_CR_HSIDIV_SHIFT) & RCC_CR_HSIDIV_MASK);
	case RCC_PLLCFGR_PLLSRC_CSI:
		return RCC_CSI_FREQUENCY;
	case RCC_PLLCFGR_PLLSRC_HSE:
		return hse_frequency;
	default:
		return 0;
	}
}

static enum rcc_osc pll_source_osc(uint8_t source)
{
	switch (source) {
	case RCC_PLLCFGR_PLLSRC_CSI:
		return RCC_CSI;
	case RCC_PLLCFGR_PLLSRC_HSE:
		return RCC_HSE;
	default:
		return RCC_HSI;
	}
}

static uint32_t pll_range(uint32_t ref_hz)
{
	if (ref_hz >= 8000000) {
		return RCC_PLLCFGR_PLLRGE_8_16MHZ;
	}
	if (ref_hz >= 4000000) {
		return RCC_PLLCFGR_PLLRGE_4_8MHZ;
	}
	if (ref_hz >= 2000000) {
		return RCC_PLLCFGR_PLLRGE_2_4MHZ;
	}
	return RCC_PLLCFGR_PLLRGE_1_2MHZ;
}

/* PLL P/Q/R register value: the divider minus one (an unused output gets 1). */
static uint32_t pll_div(uint8_t div)
{
	return ((div ? div : 1U) - 1U) & RCC_PLLDIVR_PLLPQR_MASK;
}

static void pll_setup(enum rcc_osc pll, const struct rcc_pll *config,
		      uint32_t hse_frequency)
{
	const unsigned n = pll - RCC_PLL1;
	uint32_t ref_hz = pll_input_frequency(config->pll_source, hse_frequency) /
			  config->divm;
	uint32_t cfgr;

	rcc_osc_off(pll);
	while (rcc_is_osc_ready(pll)) {
		continue;
	}

	cfgr = ((uint32_t)config->pll_source << RCC_PLLCFGR_PLLSRC_SHIFT) |
	       (pll_range(ref_hz) << RCC_PLLCFGR_PLLRGE_SHIFT) |
	       (((uint32_t)config->divm & RCC_PLLCFGR_PLLM_MASK) << RCC_PLLCFGR_PLLM_SHIFT);
	/* Medium VCO range for a 1-2 MHz input, wide range otherwise. */
	if (ref_hz < 2000000) {
		cfgr |= RCC_PLLCFGR_PLLVCOSEL;
	}
	if (config->divp) {
		cfgr |= RCC_PLLCFGR_PLLPEN;
	}
	if (config->divq) {
		cfgr |= RCC_PLLCFGR_PLLQEN;
	}
	if (config->divr) {
		cfgr |= RCC_PLLCFGR_PLLREN;
	}
	RCC_PLLCFGR(n) = cfgr;

	RCC_PLLDIVR(n) = (((uint32_t)config->divn - 1U) << RCC_PLLDIVR_PLLN_SHIFT) |
			 (pll_div(config->divp) << RCC_PLLDIVR_PLLP_SHIFT) |
			 (pll_div(config->divq) << RCC_PLLDIVR_PLLQ_SHIFT) |
			 (pll_div(config->divr) << RCC_PLLDIVR_PLLR_SHIFT);
	RCC_PLLFRACR(n) = 0;

	rcc_osc_on(pll);
	rcc_wait_for_osc_ready(pll);
}

static uint32_t sysclk_frequency(const struct rcc_clock_config *config)
{
	uint32_t hsi = RCC_HSI_FREQUENCY >> config->hsi_div;

	switch (config->sysclock_source) {
	case RCC_PLL1: {
		uint32_t ref = config->pll1.pll_source == RCC_PLLCFGR_PLLSRC_HSI ? hsi :
			       pll_input_frequency(config->pll1.pll_source,
						   config->hse_frequency);
		return ref / config->pll1.divm * config->pll1.divn /
		       config->pll1.divp;
	}
	case RCC_HSE:
		return config->hse_frequency;
	case RCC_CSI:
		return RCC_CSI_FREQUENCY;
	case RCC_HSI:
	default:
		return hsi;
	}
}

static uint32_t apb_frequency(uint32_t ahb, uint8_t ppre)
{
	return ppre < RCC_CFGR2_PPRE_DIV2 ? ahb : ahb >> (ppre - 3U);
}

void rcc_clock_setup_pll(const struct rcc_clock_config *config)
{
	const uint32_t ahb = sysclk_frequency(config) /
			     rcc_get_div_from_hpre(config->hpre);
	const uint32_t current_ws = FLASH_ACR & FLASH_ACR_LATENCY_MASK;

	/* Run from HSI while the tree is rebuilt. */
	rcc_osc_on(RCC_HSI);
	rcc_wait_for_osc_ready(RCC_HSI);
	rcc_set_sysclk_source(RCC_HSI);
	rcc_wait_for_sysclk_status(RCC_HSI);
	rcc_set_hsi_div(config->hsi_div);

	pwr_set_vos_scale(config->voltage_scale);

	if (config->hse_frequency) {
		rcc_osc_on(RCC_HSE);
		rcc_wait_for_osc_ready(RCC_HSE);
	}

	const struct rcc_pll *plls[] = { &config->pll1, &config->pll2, &config->pll3 };
	for (unsigned i = 0; i < 3; i++) {
		if (!plls[i]->divm) {
			continue;
		}
		enum rcc_osc src = pll_source_osc(plls[i]->pll_source);
		rcc_osc_on(src);
		rcc_wait_for_osc_ready(src);
		pll_setup(RCC_PLL1 + i, plls[i], config->hse_frequency);
	}

	/* More wait states before speeding up. */
	if (config->flash_waitstates > current_ws) {
		flash_set_ws(config->flash_waitstates);
		flash_set_wrhighfreq(config->flash_wrhighfreq);
	}

	rcc_set_hpre(config->hpre);
	rcc_set_ppre1(config->ppre1);
	rcc_set_ppre2(config->ppre2);
	rcc_set_ppre3(config->ppre3);

	rcc_set_sysclk_source(config->sysclock_source);
	rcc_wait_for_sysclk_status(config->sysclock_source);

	/* Fewer wait states after slowing down. */
	if (config->flash_waitstates < current_ws) {
		flash_set_ws(config->flash_waitstates);
		flash_set_wrhighfreq(config->flash_wrhighfreq);
	}

	rcc_ahb_frequency = ahb;
	rcc_apb1_frequency = apb_frequency(ahb, config->ppre1);
	rcc_apb2_frequency = apb_frequency(ahb, config->ppre2);
	rcc_apb3_frequency = apb_frequency(ahb, config->ppre3);
}

void rcc_set_usb_clksel(uint32_t sel)
{
	RCC_CCIPR4 = (RCC_CCIPR4 & ~(RCC_CCIPR4_USBSEL_MASK << RCC_CCIPR4_USBSEL_SHIFT)) |
		     ((sel & RCC_CCIPR4_USBSEL_MASK) << RCC_CCIPR4_USBSEL_SHIFT);
}

void rcc_clock_setup_hsi48(void)
{
	rcc_osc_on(RCC_HSI48);
	rcc_wait_for_osc_ready(RCC_HSI48);
	rcc_set_usb_clksel(RCC_CCIPR4_USBSEL_HSI48);
}

/**@}*/
