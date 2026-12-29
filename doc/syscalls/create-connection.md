# CREATE_CONNECTION - Create an IPC Connection

## Description

Create a new IPC connection.

## Arguments

Function number (`arg0`) is 29.

The descriptor number to bind to the new IPC connection is set in `arg1`.

The descriptor number of the associated IPC endpoint is set in `arg2`. This
must be the owner descriptor for that endpoint.

The cookie value set on the new connection is set in `arg3`.

```
    +----------------------------------------------------------------+
    |                         function = 29                          |  arg0
    +----------------------------------------------------------------+
    31                                                               0
    
    +----------------------------------------------------------------+
    |                       descriptor number                        |  arg1
    +----------------------------------------------------------------+
    31                                                               0

    +----------------------------------------------------------------+
    |                  endpoint descriptor number                    |  arg2
    +----------------------------------------------------------------+
    31                                                               0

    +----------------------------------------------------------------+
    |                          cookie value                          |  arg3
    +----------------------------------------------------------------+
    31                                                               0
```

## Return Value

On success, this function returns 0 (in `arg0`). On failure, this function
returns -1 and an error number is set (in `arg1`).

## Errors

* JINUE_EBADF if the specified descriptor is already in use.
* JINUE_EBADF if the specified endpoint descriptor is invalid, or does not
refer to an IPC endpoint, or is closed.
* JINUE_EPERM if the specified endpoint descriptor is not the owner descriptor
for that endpoint.
* JINUE_EAGAIN if the IPC connection could not be created because of
insufficient resources.
