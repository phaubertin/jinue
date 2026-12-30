/*
 * Copyright (C) 2024-2026 Philippe Aubertin.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the author nor the names of other contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef LIBC_PTHREAD_THREAD_H
#define LIBC_PTHREAD_THREAD_H

#include <pthread.h>
#include <signal.h>
#include <stddef.h>

#define THREAD_FLAG_DETACHED    (1<<0)

struct __pthread {
    struct __pthread                    *self;
    struct __pthread                    *next;
    int                                  fd;
    int                                  flags;
    volatile sig_atomic_t                cancel_state;
    volatile sig_atomic_t                cancel_type;
    volatile sig_atomic_t                is_cancel_requested;
    int                                  local_errno;
    void                                *stackaddr;
    size_t                               stacksize;
    void                                *alloc_stackaddr;
    size_t                               alloc_stacksize;
    void                                *exit_status;
    __pthread_cancellation_handler_t    *cancel_handlers;
};

#endif
