/** @defgroup rcc_defines RCC Defines
 *
 * @ingroup STM32H5xx_defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx Reset and Clock Control</b>
 *
 * @version 1.0.0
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

#ifndef LIBOPENCM3_RCC_H
#define LIBOPENCM3_RCC_H

#include <stdint.h>
#include <libopencm3/stm32/pwr.h>

/* --- RCC registers ------------------------------------------------------- */

#define RCC_CR				MMIO32(RCC_BASE + 0x000U)
#define RCC_HSICFGR			MMIO32(RCC_BASE + 0x010U)
#define RCC_CRRCR			MMIO32(RCC_BASE + 0x014U)
#define RCC_CSICFGR			MMIO32(RCC_BASE + 0x018U)
#define RCC_CFGR1			MMIO32(RCC_BASE + 0x01CU)
/* Named RCC_CFGR for the common code (MCO). */
#define RCC_CFGR			RCC_CFGR1
#define RCC_CFGR2			MMIO32(RCC_BASE + 0x020U)
#define RCC_PLL1CFGR			MMIO32(RCC_BASE + 0x028U)
#define RCC_PLL2CFGR			MMIO32(RCC_BASE + 0x02CU)
#define RCC_PLL3CFGR			MMIO32(RCC_BASE + 0x030U)
#define RCC_PLL1DIVR			MMIO32(RCC_BASE + 0x034U)
#define RCC_PLL1FRACR			MMIO32(RCC_BASE + 0x038U)
#define RCC_PLL2DIVR			MMIO32(RCC_BASE + 0x03CU)
#define RCC_PLL2FRACR			MMIO32(RCC_BASE + 0x040U)
#define RCC_PLL3DIVR			MMIO32(RCC_BASE + 0x044U)
#define RCC_PLL3FRACR			MMIO32(RCC_BASE + 0x048U)
#define RCC_PLLCFGR(n)			MMIO32(RCC_BASE + 0x028U + 4U * (n))
#define RCC_PLLDIVR(n)			MMIO32(RCC_BASE + 0x034U + 8U * (n))
#define RCC_PLLFRACR(n)			MMIO32(RCC_BASE + 0x038U + 8U * (n))
#define RCC_CIER			MMIO32(RCC_BASE + 0x050U)
#define RCC_CIFR			MMIO32(RCC_BASE + 0x054U)
#define RCC_CICR			MMIO32(RCC_BASE + 0x058U)
#define RCC_AHB1RSTR			MMIO32(RCC_BASE + 0x060U)
#define RCC_AHB2RSTR			MMIO32(RCC_BASE + 0x064U)
#define RCC_AHB4RSTR			MMIO32(RCC_BASE + 0x06CU)
#define RCC_APB1LRSTR			MMIO32(RCC_BASE + 0x074U)
#define RCC_APB1HRSTR			MMIO32(RCC_BASE + 0x078U)
#define RCC_APB2RSTR			MMIO32(RCC_BASE + 0x07CU)
#define RCC_APB3RSTR			MMIO32(RCC_BASE + 0x080U)
#define RCC_AHB1ENR			MMIO32(RCC_BASE + 0x088U)
#define RCC_AHB2ENR			MMIO32(RCC_BASE + 0x08CU)
#define RCC_AHB4ENR			MMIO32(RCC_BASE + 0x094U)
#define RCC_APB1LENR			MMIO32(RCC_BASE + 0x09CU)
#define RCC_APB1HENR			MMIO32(RCC_BASE + 0x0A0U)
#define RCC_APB2ENR			MMIO32(RCC_BASE + 0x0A4U)
#define RCC_APB3ENR			MMIO32(RCC_BASE + 0x0A8U)
#define RCC_AHB1LPENR			MMIO32(RCC_BASE + 0x0B0U)
#define RCC_AHB2LPENR			MMIO32(RCC_BASE + 0x0B4U)
#define RCC_AHB4LPENR			MMIO32(RCC_BASE + 0x0BCU)
#define RCC_APB1LLPENR			MMIO32(RCC_BASE + 0x0C4U)
#define RCC_APB1HLPENR			MMIO32(RCC_BASE + 0x0C8U)
#define RCC_APB2LPENR			MMIO32(RCC_BASE + 0x0CCU)
#define RCC_APB3LPENR			MMIO32(RCC_BASE + 0x0D0U)
#define RCC_CCIPR1			MMIO32(RCC_BASE + 0x0D8U)
#define RCC_CCIPR2			MMIO32(RCC_BASE + 0x0DCU)
#define RCC_CCIPR3			MMIO32(RCC_BASE + 0x0E0U)
#define RCC_CCIPR4			MMIO32(RCC_BASE + 0x0E4U)
#define RCC_CCIPR5			MMIO32(RCC_BASE + 0x0E8U)
#define RCC_BDCR			MMIO32(RCC_BASE + 0x0F0U)
#define RCC_RSR				MMIO32(RCC_BASE + 0x0F4U)

/* --- RCC_CR values ------------------------------------------------------- */

#define RCC_CR_PLL3RDY			(1U << 29)
#define RCC_CR_PLL3ON			(1U << 28)
#define RCC_CR_PLL2RDY			(1U << 27)
#define RCC_CR_PLL2ON			(1U << 26)
#define RCC_CR_PLL1RDY			(1U << 25)
#define RCC_CR_PLL1ON			(1U << 24)
#define RCC_CR_HSEEXT			(1U << 20)
#define RCC_CR_HSECSSON			(1U << 19)
#define RCC_CR_HSEBYP			(1U << 18)
#define RCC_CR_HSERDY			(1U << 17)
#define RCC_CR_HSEON			(1U << 16)
#define RCC_CR_HSI48RDY			(1U << 13)
#define RCC_CR_HSI48ON			(1U << 12)
#define RCC_CR_CSIKERON			(1U << 10)
#define RCC_CR_CSIRDY			(1U << 9)
#define RCC_CR_CSION			(1U << 8)
#define RCC_CR_HSIDIVF			(1U << 5)
#define RCC_CR_HSIDIV_SHIFT		3
#define RCC_CR_HSIDIV_MASK		0x3U
/** @defgroup rcc_cr_hsidiv HSI divider (HSI is 64 MHz before the divider)
 * @{*/
#define RCC_CR_HSIDIV_DIV1		0x0U
#define RCC_CR_HSIDIV_DIV2		0x1U
#define RCC_CR_HSIDIV_DIV4		0x2U
#define RCC_CR_HSIDIV_DIV8		0x3U
/**@}*/
#define RCC_CR_HSIKERON			(1U << 2)
#define RCC_CR_HSIRDY			(1U << 1)
#define RCC_CR_HSION			(1U << 0)

/* --- RCC_CFGR1 values ---------------------------------------------------- */

#define RCC_CFGR1_MCO2SEL_SHIFT		29
#define RCC_CFGR1_MCO2SEL_MASK		0x7U
#define RCC_CFGR1_MCO2PRE_SHIFT		25
#define RCC_CFGR1_MCO2PRE_MASK		0xFU
#define RCC_CFGR1_MCO1SEL_SHIFT		22
#define RCC_CFGR1_MCO1SEL_MASK		0x7U
#define RCC_CFGR1_MCO1PRE_SHIFT		18
#define RCC_CFGR1_MCO1PRE_MASK		0xFU
/* rcc_set_mco() in the common code drives MCO1. */
#define RCC_CFGR_MCO_SHIFT		RCC_CFGR1_MCO1SEL_SHIFT
#define RCC_CFGR_MCO_MASK		RCC_CFGR1_MCO1SEL_MASK
/** @defgroup rcc_cfgr1_mco1sel MCO1 source
 * @{*/
#define RCC_CFGR1_MCO1SEL_HSI		0x0U
#define RCC_CFGR1_MCO1SEL_LSE		0x1U
#define RCC_CFGR1_MCO1SEL_HSE		0x2U
#define RCC_CFGR1_MCO1SEL_PLL1Q		0x3U
#define RCC_CFGR1_MCO1SEL_HSI48		0x4U
/**@}*/
#define RCC_CFGR1_TIMPRE		(1U << 15)
#define RCC_CFGR1_RTCPRE_SHIFT		8
#define RCC_CFGR1_RTCPRE_MASK		0x3FU
#define RCC_CFGR1_STOPKERWUCK		(1U << 7)
#define RCC_CFGR1_STOPWUCK		(1U << 6)
#define RCC_CFGR1_SWS_SHIFT		3
#define RCC_CFGR1_SWS_MASK		0x3U
#define RCC_CFGR1_SW_SHIFT		0
#define RCC_CFGR1_SW_MASK		0x3U
/** @defgroup rcc_cfgr1_sw System clock switch values (also SWS)
 * @{*/
#define RCC_CFGR1_SW_HSI		0x0U
#define RCC_CFGR1_SW_CSI		0x1U
#define RCC_CFGR1_SW_HSE		0x2U
#define RCC_CFGR1_SW_PLL1		0x3U
/**@}*/

/* --- RCC_CFGR2 values ---------------------------------------------------- */

#define RCC_CFGR2_APB3DIS		(1U << 22)
#define RCC_CFGR2_APB2DIS		(1U << 21)
#define RCC_CFGR2_APB1DIS		(1U << 20)
#define RCC_CFGR2_AHB4DIS		(1U << 19)
#define RCC_CFGR2_AHB2DIS		(1U << 17)
#define RCC_CFGR2_AHB1DIS		(1U << 16)
#define RCC_CFGR2_PPRE3_SHIFT		12
#define RCC_CFGR2_PPRE2_SHIFT		8
#define RCC_CFGR2_PPRE1_SHIFT		4
#define RCC_CFGR2_PPRE_MASK		0x7U
#define RCC_CFGR2_HPRE_SHIFT		0
#define RCC_CFGR2_HPRE_MASK		0xFU

/** @defgroup rcc_cfgr2_hpre AHB prescaler
 * @{*/
#define RCC_CFGR2_HPRE_NODIV		0x0U
#define RCC_CFGR2_HPRE_DIV2		0x8U
#define RCC_CFGR2_HPRE_DIV4		0x9U
#define RCC_CFGR2_HPRE_DIV8		0xAU
#define RCC_CFGR2_HPRE_DIV16		0xBU
#define RCC_CFGR2_HPRE_DIV64		0xCU
#define RCC_CFGR2_HPRE_DIV128		0xDU
#define RCC_CFGR2_HPRE_DIV256		0xEU
#define RCC_CFGR2_HPRE_DIV512		0xFU
/**@}*/

/** @defgroup rcc_cfgr2_ppre APB1/2/3 prescalers
 * @{*/
#define RCC_CFGR2_PPRE_NODIV		0x0U
#define RCC_CFGR2_PPRE_DIV2		0x4U
#define RCC_CFGR2_PPRE_DIV4		0x5U
#define RCC_CFGR2_PPRE_DIV8		0x6U
#define RCC_CFGR2_PPRE_DIV16		0x7U
/**@}*/

/* --- RCC_PLLxCFGR values ------------------------------------------------- */

#define RCC_PLLCFGR_PLLREN		(1U << 18)
#define RCC_PLLCFGR_PLLQEN		(1U << 17)
#define RCC_PLLCFGR_PLLPEN		(1U << 16)
#define RCC_PLLCFGR_PLLM_SHIFT		8
#define RCC_PLLCFGR_PLLM_MASK		0x3FU
#define RCC_PLLCFGR_PLLVCOSEL		(1U << 5)
#define RCC_PLLCFGR_PLLFRACEN		(1U << 4)
#define RCC_PLLCFGR_PLLRGE_SHIFT	2
#define RCC_PLLCFGR_PLLRGE_MASK		0x3U
/** @defgroup rcc_pllcfgr_pllrge PLL input frequency range (after the M divider)
 * @{*/
#define RCC_PLLCFGR_PLLRGE_1_2MHZ	0x0U
#define RCC_PLLCFGR_PLLRGE_2_4MHZ	0x1U
#define RCC_PLLCFGR_PLLRGE_4_8MHZ	0x2U
#define RCC_PLLCFGR_PLLRGE_8_16MHZ	0x3U
/**@}*/
#define RCC_PLLCFGR_PLLSRC_SHIFT	0
#define RCC_PLLCFGR_PLLSRC_MASK		0x3U
/** @defgroup rcc_pllcfgr_pllsrc PLL clock source
 * @{*/
#define RCC_PLLCFGR_PLLSRC_NONE		0x0U
#define RCC_PLLCFGR_PLLSRC_HSI		0x1U
#define RCC_PLLCFGR_PLLSRC_CSI		0x2U
#define RCC_PLLCFGR_PLLSRC_HSE		0x3U
/**@}*/

/* --- RCC_PLLxDIVR values (each field holds the divider minus one) -------- */

#define RCC_PLLDIVR_PLLR_SHIFT		24
#define RCC_PLLDIVR_PLLQ_SHIFT		16
#define RCC_PLLDIVR_PLLP_SHIFT		9
#define RCC_PLLDIVR_PLLPQR_MASK		0x7FU
#define RCC_PLLDIVR_PLLN_SHIFT		0
#define RCC_PLLDIVR_PLLN_MASK		0x1FFU

/* --- RCC_PLLxFRACR values ------------------------------------------------ */

#define RCC_PLLFRACR_PLLFRACN_SHIFT	3
#define RCC_PLLFRACR_PLLFRACN_MASK	0x1FFFU

/* --- RCC_CCIPR4 values --------------------------------------------------- */

#define RCC_CCIPR4_I3C1SEL_SHIFT	24
#define RCC_CCIPR4_I2C4SEL_SHIFT	22
#define RCC_CCIPR4_I2C3SEL_SHIFT	20
#define RCC_CCIPR4_I2C2SEL_SHIFT	18
#define RCC_CCIPR4_I2C1SEL_SHIFT	16
#define RCC_CCIPR4_I2CSEL_MASK		0x3U
#define RCC_CCIPR4_SDMMC2SEL		(1U << 7)
#define RCC_CCIPR4_SDMMC1SEL		(1U << 6)
#define RCC_CCIPR4_USBSEL_SHIFT		4
#define RCC_CCIPR4_USBSEL_MASK		0x3U
/** @defgroup rcc_ccipr4_usbsel USB kernel clock source
 * @{*/
#define RCC_CCIPR4_USBSEL_NONE		0x0U
#define RCC_CCIPR4_USBSEL_PLL1Q		0x1U
/** PLL3Q on parts with PLL3, PLL2Q on the STM32H503. */
#define RCC_CCIPR4_USBSEL_PLL3Q		0x2U
#define RCC_CCIPR4_USBSEL_HSI48		0x3U
/**@}*/
#define RCC_CCIPR4_SYSTICKSEL_SHIFT	2
#define RCC_CCIPR4_SYSTICKSEL_MASK	0x3U
#define RCC_CCIPR4_OCTOSPISEL_SHIFT	0
#define RCC_CCIPR4_OCTOSPISEL_MASK	0x3U

/* --- RCC_BDCR values ----------------------------------------------------- */

#define RCC_BDCR_LSIRDY			(1U << 27)
#define RCC_BDCR_LSION			(1U << 26)
#define RCC_BDCR_LSCOSEL		(1U << 25)
#define RCC_BDCR_LSCOEN			(1U << 24)
#define RCC_BDCR_VSWRST			(1U << 16)
#define RCC_BDCR_RTCEN			(1U << 15)
#define RCC_BDCR_RTCSEL_SHIFT		8
#define RCC_BDCR_RTCSEL_MASK		0x3U
#define RCC_BDCR_LSEEXT			(1U << 7)
#define RCC_BDCR_LSECSSD		(1U << 6)
#define RCC_BDCR_LSECSSON		(1U << 5)
#define RCC_BDCR_LSEDRV_SHIFT		3
#define RCC_BDCR_LSEDRV_MASK		0x3U
#define RCC_BDCR_LSEBYP			(1U << 2)
#define RCC_BDCR_LSERDY			(1U << 1)
#define RCC_BDCR_LSEON			(1U << 0)

/* --- RCC_RSR values ------------------------------------------------------ */

#define RCC_RSR_LPWRRSTF		(1U << 31)
#define RCC_RSR_WWDGRSTF		(1U << 30)
#define RCC_RSR_IWDGRSTF		(1U << 29)
#define RCC_RSR_SFTRSTF			(1U << 28)
#define RCC_RSR_BORRSTF			(1U << 27)
#define RCC_RSR_PINRSTF			(1U << 26)
#define RCC_RSR_RMVF			(1U << 23)

/* --- Fixed oscillator frequencies ---------------------------------------- */

#define RCC_HSI_FREQUENCY		64000000U
#define RCC_CSI_FREQUENCY		4000000U
#define RCC_HSI48_FREQUENCY		48000000U

/* --- Variable definitions ------------------------------------------------ */

/* Frequencies of the system buses, kept up to date by rcc_clock_setup_pll(). */
extern uint32_t rcc_ahb_frequency;
extern uint32_t rcc_apb1_frequency;
extern uint32_t rcc_apb2_frequency;
extern uint32_t rcc_apb3_frequency;

/* --- Function prototypes ------------------------------------------------- */

enum rcc_osc {
	RCC_PLL1,
	RCC_PLL2,
	RCC_PLL3,
	RCC_HSE,
	RCC_HSI,
	RCC_CSI,
	RCC_HSI48,
	RCC_LSE,
	RCC_LSI,
};

/** Configuration of one PLL. A divm of 0 leaves the PLL off. */
struct rcc_pll {
	uint8_t pll_source;	/**< RCC_PLLCFGR_PLLSRC_xxx */
	uint8_t divm;		/**< Input divider, 1..63 */
	uint16_t divn;		/**< VCO multiplier, 4..512 */
	uint8_t divp;		/**< P divider, 1..128; 0 leaves the output off.
				     PLL1 P must be even (or 1) to drive SYSCLK. */
	uint8_t divq;		/**< Q divider, 1..128; 0 leaves the output off */
	uint8_t divr;		/**< R divider, 1..128; 0 leaves the output off */
};

/**
 * Clock tree configuration for rcc_clock_setup_pll(). The PLL input (source
 * frequency / divm) must be 1..16 MHz and the VCO 192..836 MHz (wide range,
 * used when the input is 2 MHz or more) or 150..420 MHz (medium range,
 * used for a 1..2 MHz input).
 */
struct rcc_clock_config {
	enum rcc_osc sysclock_source;	/**< RCC_PLL1, RCC_HSE, RCC_HSI or RCC_CSI */
	uint32_t hse_frequency;		/**< HSE crystal/clock in Hz, 0 if unused */
	uint8_t hsi_div;		/**< RCC_CR_HSIDIV_xxx */
	struct rcc_pll pll1, pll2, pll3;
	uint8_t hpre;			/**< RCC_CFGR2_HPRE_xxx */
	uint8_t ppre1;			/**< RCC_CFGR2_PPRE_xxx */
	uint8_t ppre2;			/**< RCC_CFGR2_PPRE_xxx */
	uint8_t ppre3;			/**< RCC_CFGR2_PPRE_xxx */
	enum pwr_vos_scale voltage_scale;
	uint8_t flash_waitstates;	/**< FLASH_ACR LATENCY for the AHB clock */
	uint8_t flash_wrhighfreq;	/**< FLASH_ACR WRHIGHFREQ for the AHB clock */
};

/** 250 MHz from the 64 MHz HSI, VOS0. */
extern const struct rcc_clock_config rcc_hsi_64mhz_250mhz;
/** 250 MHz from an 8 MHz HSE crystal, VOS0. */
extern const struct rcc_clock_config rcc_hse_8mhz_250mhz;

#define _REG_BIT(base, bit)		(((base) << 5) + (bit))

enum rcc_periph_clken {
	/* AHB1 peripherals */
	RCC_GPDMA1 = _REG_BIT(0x88, 0),
	RCC_GPDMA2 = _REG_BIT(0x88, 1),
	RCC_FLITF = _REG_BIT(0x88, 8),
	RCC_CRC = _REG_BIT(0x88, 12),
	RCC_CORDIC = _REG_BIT(0x88, 14),
	RCC_FMAC = _REG_BIT(0x88, 15),
	RCC_RAMCFG = _REG_BIT(0x88, 17),
	RCC_ETH = _REG_BIT(0x88, 19),
	RCC_ETHTX = _REG_BIT(0x88, 20),
	RCC_ETHRX = _REG_BIT(0x88, 21),
	RCC_TZSC1 = _REG_BIT(0x88, 24),
	RCC_BKPRAM = _REG_BIT(0x88, 28),
	RCC_DCACHE1 = _REG_BIT(0x88, 30),
	RCC_SRAM1 = _REG_BIT(0x88, 31),

	/* AHB2 peripherals */
	RCC_GPIOA = _REG_BIT(0x8C, 0),
	RCC_GPIOB = _REG_BIT(0x8C, 1),
	RCC_GPIOC = _REG_BIT(0x8C, 2),
	RCC_GPIOD = _REG_BIT(0x8C, 3),
	RCC_GPIOE = _REG_BIT(0x8C, 4),
	RCC_GPIOF = _REG_BIT(0x8C, 5),
	RCC_GPIOG = _REG_BIT(0x8C, 6),
	RCC_GPIOH = _REG_BIT(0x8C, 7),
	RCC_GPIOI = _REG_BIT(0x8C, 8),
	RCC_ADC = _REG_BIT(0x8C, 10),
	RCC_DAC1 = _REG_BIT(0x8C, 11),
	RCC_DCMI_PSSI = _REG_BIT(0x8C, 12),
	RCC_AES = _REG_BIT(0x8C, 16),
	RCC_HASH = _REG_BIT(0x8C, 17),
	RCC_RNG = _REG_BIT(0x8C, 18),
	RCC_PKA = _REG_BIT(0x8C, 19),
	RCC_SAES = _REG_BIT(0x8C, 20),
	RCC_SRAM2 = _REG_BIT(0x8C, 30),
	RCC_SRAM3 = _REG_BIT(0x8C, 31),

	/* AHB4 peripherals */
	RCC_OTFDEC1 = _REG_BIT(0x94, 7),
	RCC_SDMMC1 = _REG_BIT(0x94, 11),
	RCC_SDMMC2 = _REG_BIT(0x94, 12),
	RCC_FMC = _REG_BIT(0x94, 16),
	RCC_OCTOSPI1 = _REG_BIT(0x94, 20),

	/* APB1 peripherals (low word) */
	RCC_TIM2 = _REG_BIT(0x9C, 0),
	RCC_TIM3 = _REG_BIT(0x9C, 1),
	RCC_TIM4 = _REG_BIT(0x9C, 2),
	RCC_TIM5 = _REG_BIT(0x9C, 3),
	RCC_TIM6 = _REG_BIT(0x9C, 4),
	RCC_TIM7 = _REG_BIT(0x9C, 5),
	RCC_TIM12 = _REG_BIT(0x9C, 6),
	RCC_TIM13 = _REG_BIT(0x9C, 7),
	RCC_TIM14 = _REG_BIT(0x9C, 8),
	RCC_WWDG = _REG_BIT(0x9C, 11),
	RCC_OPAMP = _REG_BIT(0x9C, 13),
	RCC_SPI2 = _REG_BIT(0x9C, 14),
	RCC_SPI3 = _REG_BIT(0x9C, 15),
	RCC_COMP = _REG_BIT(0x9C, 16),
	RCC_USART2 = _REG_BIT(0x9C, 17),
	RCC_USART3 = _REG_BIT(0x9C, 18),
	RCC_UART4 = _REG_BIT(0x9C, 19),
	RCC_UART5 = _REG_BIT(0x9C, 20),
	RCC_I2C1 = _REG_BIT(0x9C, 21),
	RCC_I2C2 = _REG_BIT(0x9C, 22),
	RCC_I3C1 = _REG_BIT(0x9C, 23),
	RCC_CRS = _REG_BIT(0x9C, 24),
	RCC_USART6 = _REG_BIT(0x9C, 25),
	RCC_USART10 = _REG_BIT(0x9C, 26),
	RCC_USART11 = _REG_BIT(0x9C, 27),
	RCC_CEC = _REG_BIT(0x9C, 28),
	RCC_UART7 = _REG_BIT(0x9C, 30),
	RCC_UART8 = _REG_BIT(0x9C, 31),

	/* APB1 peripherals (high word) */
	RCC_UART9 = _REG_BIT(0xA0, 0),
	RCC_UART12 = _REG_BIT(0xA0, 1),
	RCC_DTS = _REG_BIT(0xA0, 3),
	RCC_LPTIM2 = _REG_BIT(0xA0, 5),
	RCC_FDCAN = _REG_BIT(0xA0, 9),
	RCC_UCPD1 = _REG_BIT(0xA0, 23),

	/* APB2 peripherals */
	RCC_TIM1 = _REG_BIT(0xA4, 11),
	RCC_SPI1 = _REG_BIT(0xA4, 12),
	RCC_TIM8 = _REG_BIT(0xA4, 13),
	RCC_USART1 = _REG_BIT(0xA4, 14),
	RCC_TIM15 = _REG_BIT(0xA4, 16),
	RCC_TIM16 = _REG_BIT(0xA4, 17),
	RCC_TIM17 = _REG_BIT(0xA4, 18),
	RCC_SPI4 = _REG_BIT(0xA4, 19),
	RCC_SPI6 = _REG_BIT(0xA4, 20),
	RCC_SAI1 = _REG_BIT(0xA4, 21),
	RCC_SAI2 = _REG_BIT(0xA4, 22),
	RCC_USB = _REG_BIT(0xA4, 24),

	/* APB3 peripherals */
	RCC_SBS = _REG_BIT(0xA8, 1),
	RCC_SPI5 = _REG_BIT(0xA8, 5),
	RCC_LPUART1 = _REG_BIT(0xA8, 6),
	RCC_I2C3 = _REG_BIT(0xA8, 7),
	RCC_I2C4 = _REG_BIT(0xA8, 8),
	RCC_I3C2 = _REG_BIT(0xA8, 9),
	RCC_LPTIM1 = _REG_BIT(0xA8, 11),
	RCC_LPTIM3 = _REG_BIT(0xA8, 12),
	RCC_LPTIM4 = _REG_BIT(0xA8, 13),
	RCC_LPTIM5 = _REG_BIT(0xA8, 14),
	RCC_LPTIM6 = _REG_BIT(0xA8, 15),
	RCC_VREF = _REG_BIT(0xA8, 20),
	RCC_RTCAPB = _REG_BIT(0xA8, 21),
};

enum rcc_periph_rst {
	/* AHB1 peripherals */
	RST_GPDMA1 = _REG_BIT(0x60, 0),
	RST_GPDMA2 = _REG_BIT(0x60, 1),
	RST_CRC = _REG_BIT(0x60, 12),
	RST_CORDIC = _REG_BIT(0x60, 14),
	RST_FMAC = _REG_BIT(0x60, 15),
	RST_RAMCFG = _REG_BIT(0x60, 17),
	RST_ETH = _REG_BIT(0x60, 19),
	RST_TZSC1 = _REG_BIT(0x60, 24),

	/* AHB2 peripherals */
	RST_GPIOA = _REG_BIT(0x64, 0),
	RST_GPIOB = _REG_BIT(0x64, 1),
	RST_GPIOC = _REG_BIT(0x64, 2),
	RST_GPIOD = _REG_BIT(0x64, 3),
	RST_GPIOE = _REG_BIT(0x64, 4),
	RST_GPIOF = _REG_BIT(0x64, 5),
	RST_GPIOG = _REG_BIT(0x64, 6),
	RST_GPIOH = _REG_BIT(0x64, 7),
	RST_GPIOI = _REG_BIT(0x64, 8),
	RST_ADC = _REG_BIT(0x64, 10),
	RST_DAC1 = _REG_BIT(0x64, 11),
	RST_DCMI_PSSI = _REG_BIT(0x64, 12),
	RST_AES = _REG_BIT(0x64, 16),
	RST_HASH = _REG_BIT(0x64, 17),
	RST_RNG = _REG_BIT(0x64, 18),
	RST_PKA = _REG_BIT(0x64, 19),
	RST_SAES = _REG_BIT(0x64, 20),

	/* AHB4 peripherals */
	RST_OTFDEC1 = _REG_BIT(0x6C, 7),
	RST_SDMMC1 = _REG_BIT(0x6C, 11),
	RST_SDMMC2 = _REG_BIT(0x6C, 12),
	RST_FMC = _REG_BIT(0x6C, 16),
	RST_OCTOSPI1 = _REG_BIT(0x6C, 20),

	/* APB1 peripherals (low word) */
	RST_TIM2 = _REG_BIT(0x74, 0),
	RST_TIM3 = _REG_BIT(0x74, 1),
	RST_TIM4 = _REG_BIT(0x74, 2),
	RST_TIM5 = _REG_BIT(0x74, 3),
	RST_TIM6 = _REG_BIT(0x74, 4),
	RST_TIM7 = _REG_BIT(0x74, 5),
	RST_TIM12 = _REG_BIT(0x74, 6),
	RST_TIM13 = _REG_BIT(0x74, 7),
	RST_TIM14 = _REG_BIT(0x74, 8),
	RST_OPAMP = _REG_BIT(0x74, 13),
	RST_SPI2 = _REG_BIT(0x74, 14),
	RST_SPI3 = _REG_BIT(0x74, 15),
	RST_COMP = _REG_BIT(0x74, 16),
	RST_USART2 = _REG_BIT(0x74, 17),
	RST_USART3 = _REG_BIT(0x74, 18),
	RST_UART4 = _REG_BIT(0x74, 19),
	RST_UART5 = _REG_BIT(0x74, 20),
	RST_I2C1 = _REG_BIT(0x74, 21),
	RST_I2C2 = _REG_BIT(0x74, 22),
	RST_I3C1 = _REG_BIT(0x74, 23),
	RST_CRS = _REG_BIT(0x74, 24),
	RST_USART6 = _REG_BIT(0x74, 25),
	RST_USART10 = _REG_BIT(0x74, 26),
	RST_USART11 = _REG_BIT(0x74, 27),
	RST_CEC = _REG_BIT(0x74, 28),
	RST_UART7 = _REG_BIT(0x74, 30),
	RST_UART8 = _REG_BIT(0x74, 31),

	/* APB1 peripherals (high word) */
	RST_UART9 = _REG_BIT(0x78, 0),
	RST_UART12 = _REG_BIT(0x78, 1),
	RST_DTS = _REG_BIT(0x78, 3),
	RST_LPTIM2 = _REG_BIT(0x78, 5),
	RST_FDCAN = _REG_BIT(0x78, 9),
	RST_UCPD1 = _REG_BIT(0x78, 23),

	/* APB2 peripherals */
	RST_TIM1 = _REG_BIT(0x7C, 11),
	RST_SPI1 = _REG_BIT(0x7C, 12),
	RST_TIM8 = _REG_BIT(0x7C, 13),
	RST_USART1 = _REG_BIT(0x7C, 14),
	RST_TIM15 = _REG_BIT(0x7C, 16),
	RST_TIM16 = _REG_BIT(0x7C, 17),
	RST_TIM17 = _REG_BIT(0x7C, 18),
	RST_SPI4 = _REG_BIT(0x7C, 19),
	RST_SPI6 = _REG_BIT(0x7C, 20),
	RST_SAI1 = _REG_BIT(0x7C, 21),
	RST_SAI2 = _REG_BIT(0x7C, 22),
	RST_USB = _REG_BIT(0x7C, 24),

	/* APB3 peripherals */
	RST_SPI5 = _REG_BIT(0x80, 5),
	RST_LPUART1 = _REG_BIT(0x80, 6),
	RST_I2C3 = _REG_BIT(0x80, 7),
	RST_I2C4 = _REG_BIT(0x80, 8),
	RST_I3C2 = _REG_BIT(0x80, 9),
	RST_LPTIM1 = _REG_BIT(0x80, 11),
	RST_LPTIM3 = _REG_BIT(0x80, 12),
	RST_LPTIM4 = _REG_BIT(0x80, 13),
	RST_LPTIM5 = _REG_BIT(0x80, 14),
	RST_LPTIM6 = _REG_BIT(0x80, 15),
	RST_VREF = _REG_BIT(0x80, 20),
};

#undef _REG_BIT

#include <libopencm3/stm32/common/rcc_common_all.h>

BEGIN_DECLS

void rcc_osc_on(enum rcc_osc osc);
void rcc_osc_off(enum rcc_osc osc);
void rcc_css_enable(void);
void rcc_css_disable(void);

/** Set the HSI divider (HSI is 64 MHz; the reset value is /2). */
void rcc_set_hsi_div(uint32_t div);
/** Select the system clock: RCC_PLL1, RCC_HSE, RCC_HSI or RCC_CSI. */
void rcc_set_sysclk_source(enum rcc_osc osc);
/** @returns the current system clock, as an RCC_CFGR1_SW_xxx value. */
uint32_t rcc_system_clock_source(void);
void rcc_wait_for_sysclk_status(enum rcc_osc osc);

void rcc_set_hpre(uint32_t hpre);
void rcc_set_ppre1(uint32_t ppre);
void rcc_set_ppre2(uint32_t ppre);
void rcc_set_ppre3(uint32_t ppre);

/**
 * Set up the whole clock tree: voltage scale, oscillators, PLLs, bus
 * prescalers, flash wait states, then switch SYSCLK. Updates
 * rcc_ahb_frequency and the rcc_apbN_frequency variables.
 */
void rcc_clock_setup_pll(const struct rcc_clock_config *config);

/** Select the USB kernel clock, an RCC_CCIPR4_USBSEL_xxx value. */
void rcc_set_usb_clksel(uint32_t sel);

/**
 * Start the HSI48 and select it as the USB clock. Use with
 * crs_autotrim_usb_enable() to keep it trimmed to the host's frames.
 */
void rcc_clock_setup_hsi48(void);

END_DECLS

/**@}*/

#endif
