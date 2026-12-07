/****************************************************************************
 * arch/risc-v/src/mbv/mbv_cache.c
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

#include <stddef.h>
#include <stdint.h>

#include <nuttx/cache.h>

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_invalidate_icache_all
 *
 * Description:
 *   Invalidate the whole instruction cache.  The MicroBlaze V has no
 *   per-line operation for it; fence.i (Zifencei) invalidates it all.
 *
 ****************************************************************************/

void up_invalidate_icache_all(void)
{
  __asm__ __volatile__("fence.i" ::: "memory");
}

/****************************************************************************
 * Name: up_coherent_dcache
 *
 * Description:
 *   Make code just written to memory visible to instruction fetch, as the
 *   ELF loader needs before it starts a program.  The data cache is
 *   write-through (C_DCACHE_USE_WRITEBACK = 0), so the stores are already
 *   in memory once they complete: fence orders them before fence.i, which
 *   drops the stale instruction cache lines.  The range is not used,
 *   fence.i always works on the whole cache.
 *
 ****************************************************************************/

void up_coherent_dcache(uintptr_t addr, size_t len)
{
  UNUSED(addr);
  UNUSED(len);

  __asm__ __volatile__("fence rw, rw\n\tfence.i" ::: "memory");
}
