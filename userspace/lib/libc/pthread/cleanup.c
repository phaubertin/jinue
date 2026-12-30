/*
 * Copyright (C) 2026 Philippe Aubertin.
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

#include <jinue/jinue.h>
#include <pthread.h>
#include <stdbool.h>
#include <stddef.h>
#include "cleanup.h"
#include "thread.h"

void __pthread_cleanup_push(__pthread_cancellation_handler_t *handler) {
    pthread_t thread = pthread_self();
    handler->next           = thread->cancel_handlers;
    thread->cancel_handlers = handler;
}

static bool do_pop(bool execute) {
    pthread_t thread = pthread_self();

    if(thread->cancel_handlers == NULL) {
        return false;
    }

    if(execute) {
        thread->cancel_handlers->routine(thread->cancel_handlers->arg);
    }

    thread->cancel_handlers = thread->cancel_handlers->next;

    return true;
}

void __pthread_cleanup_pop(int execute) {
    (void)do_pop(!!execute);
}

void __pthread_cleanup_execute_all(void) {
    while(do_pop(true)) {}
}
