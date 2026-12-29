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

#include <jinue/shared/asm/permissions.h>
#include <kernel/domain/alloc/slab.h>
#include <kernel/domain/entities/connection.h>
#include <kernel/domain/entities/object.h>

static void cache_ctor_op(void *buffer, size_t size);

static void destroy_op(object_header_t *object);

static void free_op(object_header_t *object);

static const object_type_t object_type = {
    .all_permissions    = JINUE_PERM_SEND,
    .name               = "endpoint",
    .size               = sizeof(endpoint_t),
    .open               = NULL,
    .close              = NULL,
    .destroy            = destroy_op,
    .free               = free_op,
    .cache_ctor         = cache_ctor_op,
    .cache_dtor         = NULL
};

/** runtime type definition for a connection object */
const object_type_t *object_type_connection = &object_type;

/** slab cache used for allocating connection objects */
static slab_cache_t connection_cache;

/**
 * Object constructor for connection slab cache
 *
 * @param buffer connection object being constructed
 * @param size size in bytes of the connection object (ignored)
 */
static void cache_ctor_op(void *buffer, size_t size) {
    connection_t *connection = buffer;
    
    object_init_header(&connection->header, object_type_connection);
}

/**
 * Destroy an IPC connection
 * 
 * This function is defined as the "destroy" op in the runtime type definition.
 *
 * @param object the connection object
 */
static void destroy_op(object_header_t *object) {
    connection_t *connection = (connection_t *)object;

    object_sub_ref(&connection->endpoint->header);
    connection->endpoint = NULL;
}

/**
 * Free an IPC connection
 * 
 * This function is defined as the "free" op in the runtime type definition,
 * called automatically when the connection's reference count falls to zero.
 *
 * @param object the connection object
 */
static void free_op(object_header_t *object) {
    slab_cache_free(object);
}

/**
 * Initialize the connection slab cache
 */
void initialize_connection_cache(void) {
    init_object_cache(&connection_cache, object_type_connection);
}

connection_t *connection_new(endpoint_t *endpoint, uintptr_t cookie) {
    connection_t *connection = slab_cache_alloc(&connection_cache);

    if(connection != NULL) {
        object_add_ref(&endpoint->header);
        object_reset_header(&connection->header);
        connection->endpoint    = endpoint;
        connection->cookie      = cookie;
    }

    return connection;
}
