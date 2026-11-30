/****************************************************************************
 * boards/risc-v/mbv/mbv-arty/src/mbv_buttons.c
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

#include <errno.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/board.h>
#include <nuttx/irq.h>
#include <arch/board/board.h>

#include "riscv_internal.h"
#include "hardware/mbv_axi_gpio.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Buttons 0-3 are channel 1 of the button/switch AXI GPIO (BTN0-BTN3),
 * 4-7 channel 2 (SW0-SW3).  Both channels are inputs only (C_ALL_INPUTS).
 * The GPIO raises one level interrupt (INTC input 3) for any change on an
 * input of a channel enabled in IP IER; the IP ISR bit stays set until it
 * is written back.
 */

#define BTN_PER_CHANNEL         4
#define BTN_CH_MASK             ((1u << BTN_PER_CHANNEL) - 1)
#define BTN_CHANNEL(id)         ((id) < BTN_PER_CHANNEL ? 0 : 1)

#define BTN_REG(off)            (MBV_GPIO_BTN_BASE + (off))

/****************************************************************************
 * Private Data
 ****************************************************************************/

#ifdef CONFIG_ARCH_IRQBUTTONS
static xcpt_t g_btn_handler[NUM_BUTTONS];
static void  *g_btn_arg[NUM_BUTTONS];
static bool   g_btn_attached;
#endif

/****************************************************************************
 * Private Functions
 ****************************************************************************/

#ifdef CONFIG_ARCH_IRQBUTTONS
/****************************************************************************
 * Name: mbv_buttons_interrupt
 *
 * Description:
 *   AXI GPIO interrupt: acknowledge the channels that changed in IP ISR
 *   (this clears the level request before the AXI INTC is acknowledged)
 *   and call the handlers of the buttons on them.
 *
 ****************************************************************************/

static int mbv_buttons_interrupt(int irq, void *context, void *arg)
{
  uint32_t isr;
  int id;

  isr = getreg32(BTN_REG(AXI_GPIO_ISR_OFFSET)) &
        (AXI_GPIO_INT_CH1 | AXI_GPIO_INT_CH2);
  putreg32(isr, BTN_REG(AXI_GPIO_ISR_OFFSET));    /* Toggle on write */

  for (id = 0; id < NUM_BUTTONS; id++)
    {
      if (g_btn_handler[id] != NULL &&
          (isr & (1 << BTN_CHANNEL(id))) != 0)
        {
          g_btn_handler[id](irq, context, g_btn_arg[id]);
        }
    }

  return OK;
}

/* Enable the GPIO interrupt of every channel with a handler */

static void mbv_buttons_update_ier(void)
{
  uint32_t ier = 0;
  int id;

  for (id = 0; id < NUM_BUTTONS; id++)
    {
      if (g_btn_handler[id] != NULL)
        {
          ier |= 1 << BTN_CHANNEL(id);
        }
    }

  /* Forget changes from while the channel was disabled */

  putreg32(getreg32(BTN_REG(AXI_GPIO_ISR_OFFSET)) & ~ier &
           (AXI_GPIO_INT_CH1 | AXI_GPIO_INT_CH2),
           BTN_REG(AXI_GPIO_ISR_OFFSET));
  putreg32(ier, BTN_REG(AXI_GPIO_IER_OFFSET));
}
#endif /* CONFIG_ARCH_IRQBUTTONS */

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: board_button_initialize
 ****************************************************************************/

uint32_t board_button_initialize(void)
{
#ifdef CONFIG_ARCH_IRQBUTTONS
  putreg32(0, BTN_REG(AXI_GPIO_IER_OFFSET));
  putreg32(getreg32(BTN_REG(AXI_GPIO_ISR_OFFSET)),
           BTN_REG(AXI_GPIO_ISR_OFFSET));
  putreg32(AXI_GPIO_GIER_GIE, BTN_REG(AXI_GPIO_GIER_OFFSET));
#endif

  return NUM_BUTTONS;
}

/****************************************************************************
 * Name: board_buttons
 ****************************************************************************/

uint32_t board_buttons(void)
{
  return (getreg32(BTN_REG(AXI_GPIO_DATA_OFFSET)) & BTN_CH_MASK) |
         ((getreg32(BTN_REG(AXI_GPIO2_DATA_OFFSET)) & BTN_CH_MASK) <<
          BTN_PER_CHANNEL);
}

/****************************************************************************
 * Name: board_button_irq
 *
 * Description:
 *   Attach (irqhandler != NULL) or detach the handler of one button.  The
 *   GPIO interrupt is per channel, so a handler is called for any change
 *   on its channel and has to sample board_buttons().
 *
 ****************************************************************************/

#ifdef CONFIG_ARCH_IRQBUTTONS
int board_button_irq(int id, xcpt_t irqhandler, void *arg)
{
  irqstate_t flags;
  int ret = OK;

  if ((unsigned int)id >= NUM_BUTTONS)
    {
      return -EINVAL;
    }

  flags = enter_critical_section();

  if (!g_btn_attached)
    {
      ret = irq_attach(MBV_IRQ_GPIO_BTN, mbv_buttons_interrupt, NULL);
      if (ret < 0)
        {
          leave_critical_section(flags);
          return ret;
        }

      g_btn_attached = true;
      up_enable_irq(MBV_IRQ_GPIO_BTN);
    }

  g_btn_handler[id] = irqhandler;
  g_btn_arg[id]     = arg;
  mbv_buttons_update_ier();

  leave_critical_section(flags);
  return ret;
}
#endif
