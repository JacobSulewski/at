# Class Layout
Classes have 4 required functions:
- create
- destroy
- init
- dispose

Optional functions include:
- equals
- copy
- validate
- to_string
- hashcode

Let us focus on the first four and their significance in safe memory management.
# Functions
## Create
`create` will completely handle the resource management of an collective. It will allocate memory for the collective itself and any internal resources. Its return type is a handle to the collective. If allocation fails, it will return an `NULL` pointer.
___
## Destroy
`destroy` is counter function to create and will `destroy` any allocated memory for the created handle. Calling `destroy` on a handle not created by `create` is a logical error, whose behavior is undefined (this will very likely result in a double free). However, calling `destroy` on **ANY** handle returned by `create`, even multiple times, is safe.
___
## Init
`init` handles only the internal resource management of an collective and assumes that the handle passed has space preallocated. It will then handle any internal memory allocation and initialization given its parameters. Under the hood it will also 'zero' out the collective before doing any initialization steps. Calling `init` subsequently (without a proper `dispose`) is undefined and will likely result in a memory leak. The return type of `init` is 0 (SUCCESS) if the resulting state of the collective is valid. If any other return value is returned then the collective is left in a indeterminate state and may have partially allocated resources. It is important to call `dispose` to properly clean up and partially allocated resouces. Failing to do so will likely result in a memory leak. Attempting to invoke class functions on an collective with indetermintate state is undefined behavior. ( Note : You may call `init` on a handle that has been `disposed`. )
___
## Dispose
`dispose` is the counter function to `init` and will cleanup any internal resources of the collective, leaving the collective in a undeterminate state. It is a logical error to call dispose before calling `init`, whose behavior is undefined (this will very likely result in a double free). However, calling `dispose` on **ANY** handle initialized by `init`, even multiple times, is safe. Under the hood this will be accomplished by setting free'd resources to `NULL`.

# Macros
## The `using` macro
There is a macro whose signature is `using(open, close)` whose first parameter will be executed at the begining of the following block and whose second parameter **will** be executed at the end of the block. If the 'open' fails, the 'close' will still be called, if present, the optional 'else' block will then be executed. You must declare the pointer outside fo the macro call.
```
struct foo *foo;
using(foo = foo_create(), foo_destroy(&foo)) {
    // * use foo
} else {
    printf("Could not create foo \n");
}
```
___
## The `scope` macro
There is a macro whose signature is scope(pointer, size). Where the first parameter is the pointer that you want to be allocated and size is the size of the collective that you want assigned to that pointer. This will handle the allocation and deallocation of memory of the collective while the collective is in `scope`. There is also the optional 'else' block that will be called if collective allocation fails. You must decalre the pointer outside of the macro call.
```
srtuct foo *foo;
scope(foo, sizeof(struct foo)) {
    // * use foo
} else {
    printf("Could not allocate for foo \n");
}
```
Or even, you could nest them when initializing tuning. This eliminates the need for crazy `goto`'s or weird initialization logic. For example:
```
struct foobar *foobar_create()
{
    struct foo *foo;
    struct bar *bar;
    struct foobar *foobar;
    
    scope(foo, sizeof(struct foo))
    scope(bar, sizeof(struct bar))
    scope(foobar, sizeof(struct foobar)) {
        *foobar = (struct foobar) {
            .foo = foo,
            .bar = bar,
        }
        return foobar;
    }
    return NULL;
}
``` 
If any of the allocations fail before it reaches foobar, then all previous allocations will be cleaned up and NULL will be returned. If you reach foobar than the clean up step will never be called those returning a valid pointer!