/****************************************************************************
 * boards/risc-v/mbv/mbv-arty/src/mbv_userleds.c
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <stdbool.h>
#include <stdint.h>

#include <nuttx/board.h>
#include <nuttx/irq.h>
#include <arch/board/board.h>

#include "riscv_internal.h"
#include "hardware/mbv_axi_gpio.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* User LEDs 0-3 are channel 1 of the LED AXI GPIO (LD4-LD7), 4-15 are
 * channel 2 (the RGB LEDs), see include/board.h.  Both channels are
 * outputs only (C_ALL_OUTPUTS), GPIO_TRI is not used.
 */

#define LED_CH1_COUNT           4
#define LED_CH1_MASK            ((1u << LED_CH1_COUNT) - 1)
#define LED_CH2_MASK            0xfffu

#define LED_DATA                (MBV_GPIO_LED_BASE + AXI_GPIO_DATA_OFFSET)
#define LED_DATA2               (MBV_GPIO_LED_BASE + AXI_GPIO2_DATA_OFFSET)

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static uint32_t mbv_leds_get(void)
{
  return (getreg32(LED_DATA) & LED_CH1_MASK) |
         ((getreg32(LED_DATA2) & LED_CH2_MASK) << LED_CH1_COUNT);
}

static void mbv_leds_set(uint32_t ledset)
{
  putreg32(ledset & LED_CH1_MASK, LED_DATA);
  putreg32((ledset >> LED_CH1_COUNT) & LED_CH2_MASK, LED_DATA2);
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_userled_initialize
 ****************************************************************************/

uint32_t board_userled_initialize(void)
{
  mbv_leds_set(0);
  return BOARD_NLEDS;
}

/****************************************************************************
 * Name: board_userled
 ****************************************************************************/

void board_userled(int led, bool ledon)
{
  irqstate_t flags;
  uint32_t ledset;

  if ((unsigned int)led >= BOARD_NLEDS)
    {
      return;
    }

  flags  = enter_critical_section();
  ledset = mbv_leds_get();
  ledset = ledon ? ledset | (1u << led) : ledset & ~(1u << led);
  mbv_leds_set(ledset);
  leave_critical_section(flags);
}

/****************************************************************************
 * Name: board_userled_all
 ****************************************************************************/

void board_userled_all(uint32_t ledset)
{
  mbv_leds_set(ledset);
}

/****************************************************************************
 * Name: board_userled_getall
 ****************************************************************************/

#ifdef CONFIG_USERLED_LOWER_READSTATE
void board_userled_getall(uint32_t *ledset)
{
  *ledset = mbv_leds_get();
}
#endif
