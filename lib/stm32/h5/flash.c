/** @addtogroup flash_file FLASH peripheral API
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 STM32H5xx Flash Control (non-secure)</b>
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

#include <string.h>
#include <libopencm3/stm32/flash.h>

void flash_unlock(void)
{
	if (FLASH_NSCR & FLASH_NSCR_LOCK) {
		FLASH_NSKEYR = FLASH_NSKEYR_KEY1;
		FLASH_NSKEYR = FLASH_NSKEYR_KEY2;
	}
}

void flash_lock(void)
{
	FLASH_NSCR |= FLASH_NSCR_LOCK;
}

void flash_lock_option_bytes(void)
{
	FLASH_OPTCR |= FLASH_OPTCR_OPTLOCK;
}

bool flash_is_busy(void)
{
	return (FLASH_NSSR & (FLASH_NSSR_BSY | FLASH_NSSR_WBNE |
			      FLASH_NSSR_DBNE)) != 0U;
}

void flash_clear_status_flags(void)
{
	FLASH_NSCCR = FLASH_NSCCR_CLR_ALL;
}

bool flash_wait_for_last_operation(void)
{
	while (flash_is_busy()) {
		continue;
	}
	return (FLASH_NSSR & FLASH_NSSR_ERROR_MASK) == 0U;
}

void flash_set_wrhighfreq(uint32_t delay)
{
	FLASH_ACR = (FLASH_ACR & ~(FLASH_ACR_WRHIGHFREQ_MASK << FLASH_ACR_WRHIGHFREQ_SHIFT)) |
		    ((delay & FLASH_ACR_WRHIGHFREQ_MASK) << FLASH_ACR_WRHIGHFREQ_SHIFT);
}

static bool flash_erase(uint32_t cr)
{
	flash_wait_for_last_operation();
	flash_clear_status_flags();
	FLASH_NSCR = cr;
	FLASH_NSCR = cr | FLASH_NSCR_STRT;
	bool ok = flash_wait_for_last_operation();
	FLASH_NSCR = 0;
	return ok;
}

bool flash_erase_sector(enum flash_bank bank, uint8_t sector)
{
	return flash_erase(FLASH_NSCR_SER |
			   ((sector & FLASH_NSCR_SNB_MASK) << FLASH_NSCR_SNB_SHIFT) |
			   (bank == FLASH_BANK_2 ? FLASH_NSCR_BKSEL : 0U));
}

bool flash_erase_bank(enum flash_bank bank)
{
	return flash_erase(FLASH_NSCR_BER |
			   (bank == FLASH_BANK_2 ? FLASH_NSCR_BKSEL : 0U));
}

bool flash_program(uintptr_t address, const uint8_t *data, size_t len)
{
	bool ok = true;

	flash_wait_for_last_operation();
	flash_clear_status_flags();
	FLASH_NSCR = FLASH_NSCR_PG;

	volatile uint32_t *dest =
		(volatile uint32_t *)(address & ~(uintptr_t)(FLASH_PROGRAM_SIZE - 1U));
	size_t skip = address & (FLASH_PROGRAM_SIZE - 1U);

	while (len) {
		uint32_t block[FLASH_PROGRAM_SIZE / 4];
		size_t n = FLASH_PROGRAM_SIZE - skip;

		if (n > len) {
			n = len;
		}
		memset(block, 0xFF, sizeof(block));
		memcpy((uint8_t *)block + skip, data, n);

		/* Four word writes fill the write buffer and start programming. */
		for (size_t i = 0; i < FLASH_PROGRAM_SIZE / 4; i++) {
			dest[i] = block[i];
		}
		if (!flash_wait_for_last_operation()) {
			ok = false;
			break;
		}

		dest += FLASH_PROGRAM_SIZE / 4;
		data += n;
		len -= n;
		skip = 0;
	}

	FLASH_NSCR = 0;
	return ok;
}

/**@}*/
