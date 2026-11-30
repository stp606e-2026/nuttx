/****************************************************************************
 * boards/risc-v/mbv/mbv-arty/include/board.h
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

#ifndef __BOARDS_RISCV_MBV_MBV_ARTY_INCLUDE_BOARD_H
#define __BOARDS_RISCV_MBV_MBV_ARTY_INCLUDE_BOARD_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Memory map of the soc_bd design, bitstream v0.3 (M6.1).  The image is linked to
 * CONFIG_RAM_START: the 256 KiB LMB BRAM to be embedded in the bitstream or
 * the DDR to be loaded over JTAG.
 */

#define MBV_BRAM_BASE           0x00000000
#define MBV_BRAM_SIZE           (256 * 1024)
#define MBV_DDR_BASE            0x80000000
#define MBV_DDR_SIZE            (256 * 1024 * 1024)

/* AXI INTC inputs, in the order of the xlconcat of the block design (3
 * inputs up to bitstream v0.2, the GPIO and EthernetLite came with v0.3)
 */

#define MBV_INTC_NINPUTS        5
#define MBV_INTC_IN_TIMER0      0  /* AXI Timer (system tick) */
#define MBV_INTC_IN_UARTLITE    1  /* AXI UART Lite */
#define MBV_INTC_IN_QSPI        2  /* AXI Quad SPI (SD card) */
#define MBV_INTC_IN_GPIO_BTN    3  /* AXI GPIO, buttons and switches */
#define MBV_INTC_IN_ETHLITE     4  /* AXI EthernetLite */

/* Edge-triggered AXI INTC inputs (C_KIND_OF_INTR = 0xfffffff6 in the
 * hardware handoff): the UART Lite, Quad SPI and EthernetLite interrupts
 * are rising edges, the AXI Timer and the GPIO interrupts are level high.
 */

#define MBV_INTC_EDGE_INPUTS    ((1 << MBV_INTC_IN_UARTLITE) | \
                                 (1 << MBV_INTC_IN_QSPI) | \
                                 (1 << MBV_INTC_IN_ETHLITE))

/* NuttX IRQ numbers of the AXI INTC inputs above (MBV_IRQ_INTC() comes
 * from <arch/irq.h>)
 */

#define MBV_IRQ_UARTLITE        MBV_IRQ_INTC(MBV_INTC_IN_UARTLITE)
#define MBV_IRQ_QSPI            MBV_IRQ_INTC(MBV_INTC_IN_QSPI)
#define MBV_IRQ_GPIO_BTN        MBV_IRQ_INTC(MBV_INTC_IN_GPIO_BTN)
#define MBV_IRQ_ETHLITE         MBV_IRQ_INTC(MBV_INTC_IN_ETHLITE)

/* Peripheral base addresses not owned by the chip layer */

#define MBV_GPIO_LED_BASE       0x40000000
#define MBV_GPIO_BTN_BASE       0x40010000
#define MBV_UARTLITE_BASE       0x40600000
#define MBV_ETHLITE_BASE        0x40e00000
#define MBV_QSPI_BASE           0x44a00000

/* AXI Quad SPI: the SD card (HW-125 module on Pmod JA) is on slave select
 * 0.  SCK is fixed in hardware to ext_spi_clk (5 MHz) / C_SCK_RATIO (16).
 */

#define MBV_QSPI_FIFO_DEPTH     256
#define MBV_QSPI_SCK_FREQUENCY  312500

/* User LEDs (/dev/userleds), all on the LED AXI GPIO (outputs, active
 * high): channel 1 drives LD4-LD7, channel 2 the RGB LEDs LD0-LD3, three
 * bits each (blue, green, red).
 */

#define BOARD_LED_LD4           0
#define BOARD_LED_LD5           1
#define BOARD_LED_LD6           2
#define BOARD_LED_LD7           3
#define BOARD_LED_RGB(n, c)     (4 + 3 * (n) + (c)) /* n: LD0-LD3 */
#define BOARD_LED_RGB_BLUE      0
#define BOARD_LED_RGB_GREEN     1
#define BOARD_LED_RGB_RED       2
#define BOARD_NLEDS             16

#define BOARD_LED_LD4_BIT       (1 << BOARD_LED_LD4)
#define BOARD_LED_LD5_BIT       (1 << BOARD_LED_LD5)
#define BOARD_LED_LD6_BIT       (1 << BOARD_LED_LD6)
#define BOARD_LED_LD7_BIT       (1 << BOARD_LED_LD7)

/* Buttons (/dev/buttons), all on the button/switch AXI GPIO (inputs,
 * active high, one interrupt per channel): BTN0-BTN3 on channel 1 and the
 * slide switches SW0-SW3 on channel 2, reported as buttons 4-7.
 */

#define BUTTON_BTN0             0
#define BUTTON_BTN1             1
#define BUTTON_BTN2             2
#define BUTTON_BTN3             3
#define BUTTON_SW0              4
#define BUTTON_SW1              5
#define BUTTON_SW2              6
#define BUTTON_SW3              7
#define NUM_BUTTONS             8

#define BUTTON_BTN0_BIT         (1 << BUTTON_BTN0)
#define BUTTON_BTN1_BIT         (1 << BUTTON_BTN1)
#define BUTTON_BTN2_BIT         (1 << BUTTON_BTN2)
#define BUTTON_BTN3_BIT         (1 << BUTTON_BTN3)
#define BUTTON_SW0_BIT          (1 << BUTTON_SW0)
#define BUTTON_SW1_BIT          (1 << BUTTON_SW1)
#define BUTTON_SW2_BIT          (1 << BUTTON_SW2)
#define BUTTON_SW3_BIT          (1 << BUTTON_SW3)

#endif /* __BOARDS_RISCV_MBV_MBV_ARTY_INCLUDE_BOARD_H */
