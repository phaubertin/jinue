/*
 * Copyright (C) 2026 Philippe Aubertin.
 * All rights reserved.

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

#include <jinue/shared/asm/errno.h>
#include <kernel/application/syscalls.h>
#include <kernel/domain/entities/descriptor.h>
#include <kernel/domain/entities/connection.h>
#include <kernel/domain/entities/object.h>
#include <kernel/domain/entities/process.h>

static int with_endpoint_desc(
        process_t       *process,
        int              fd,
        descriptor_t    *endpoint_desc,
        uintptr_t        cookie
    ) {

    endpoint_t *endpoint = descriptor_get_endpoint(endpoint_desc);

    if(endpoint == NULL) {
        return -JINUE_EBADF;
    }

    if(! descriptor_is_owner(endpoint_desc)) {
        return -JINUE_EPERM;
    }

    int status = descriptor_reserve_unused(process, fd);

    if(status < 0) {
        return status;
    }

    connection_t *connection = connection_new(endpoint, cookie);

    if(connection == NULL) {
        descriptor_free_reservation(process, fd);
        return -JINUE_EAGAIN;
    }

    descriptor_t desc;
    desc.object = connection_object(connection);
    desc.flags  = DESC_FLAG_OWNER | object_type_connection->all_permissions;
    desc.cookie = 0;

    descriptor_open(process, fd, &desc);

    return 0;
}

/**
 * Create an IPC connection owned by the current thread
 *
 * @param fd descriptor number assigned to new connection
 * @param endpoint_fd endpoint descriptor number
 * @param cookie cookie value set on ne connection
 * @return zero on success, negated error number on error
 *
 */
int create_connection(int fd, int endpoint_fd, uintptr_t cookie) {
    process_t *process = get_current_process();

    descriptor_t endpoint_desc;
    int status = descriptor_access_object(&endpoint_desc, process, endpoint_fd);

    if(status < 0) {
        return status;
    }

    status = with_endpoint_desc(process, fd, &endpoint_desc, cookie);

    descriptor_unreference_object(&endpoint_desc);

    return status;
}
