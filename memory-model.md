# Quyk memory model

Quyk uses **arena allocation** model. In this model the language that invokes
quyk program has to allocate memory for the quyk program computation (if the
program does allocations). If not enough memory is allocated this leads to
runtime errors when invoking a function.

There is no free function nor operator to explicitly free memory, but if
a lot of allocations are needed memory freeing can be handled with `scope`
construct, which can also control where allocations happen (see bellow).

## Scopes

Construct `scope` serves for managing memory lifetimes without explicit freeing.
All memory allocated inside of one scope will be freed at the end of this scope.

```swift
scope {
    var a = [0i8; 1024] // 1024 bytes allocated in the arena
    // computation
} // Here is a freed

a[0] = 5i1 // Error - accessing freed memory
```

Scope can also take an argument, which specifies which memory will be used as
the default place for allocations inside of this scope:
* `any` - Default. Compiler will chose the location.
* `arena` - Arena allocated (usually heap).
* `stack` - On stack of quyk function.
* `gpu` - In device memory of GPU.

```swift
scope stack {
    var a = [0i32; 8] // 32 bytes allocated on stack
    // Computation 
}
```

Without a scope the function itself serves as a scope and all allocated memory
is freed on return from the function.

Scopes can be nested.

```swift
scope arena {
    var a = [0u8; 512]
    scope stack {
        var b = [0u8; 32]
    } // b is freed

    a[1] = b[0] // Error - b is freed already here
} // a is freed
```

## Overriding default allocation place

Allocation will be done in the place specified by a parent scope or if none is
used then compiler will decide this. To explicitly choose a place where an
allocation should happen, the `place` annotation can be used.

```swift
fun foo() {
    @align(8)
    @place(stack) // Without this compiler would choose place.
    var a = [1,2,3,4,5,6,7,8]

    scope arena { // New memory scope with default place being arena.
        // @place(arena) can be used, but is redundant.
        var b = [-1i8; 128] // Forced to be in arena.

        @place(stack) // Forced to be in stack.
        var c = [0,-1,-2,-3,-4,-5,-6,-7]
    }

    var d = [42, 43, 44, 45] @!align(8) @!place(arena)
}
```

## Memory assumptions

Since the arena is hanled by the host language some assumptions might help
quyk optimize better. Such as information if the arena memory is all zeroes,
which can then help avoid zeroing memory for `zeroinit`.

Memory attributes:
* `mem_arena_zeroed(<true|false>)` - `false` by default. If true then quyk can
  assume that the arena memory contains only zeroes.
* `mem_arena_aligned(<u8>)` - `1` by default. Tells if the memory of arena is
  aligned by how many bytes.

```swift
@!mem_arena_zeroed(true)

fun foo() {
    scope arena {
        // Same as noinit. Memory will be only allocated but not zeroed out
        // since mem_arena_zeroed is used.
        var arr:0u8[64] = zeroinit
        // computation
    }
}
```

## Arena requirements

Arena allocated by the host language has a few requirements for quyk to work
properly and efficiently.
* Arena has to be contiguous.
* Arena has to allow writing and reading to quyk process.
* Arena has to be big enough for all allocations to fit in - if not runtime
  error will be returned.