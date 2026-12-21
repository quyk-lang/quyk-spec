# Quyk constructs

Quyk uses C-style syntax that aims to be clean and readable even without
syntax highlighting which it often might not get when embedded.

## Non-code

### Expression ends

An expression can be ended with a new line or a `;`.
```swift
var a = 42i8
var b = true; var c = false
```

### Comments

C-style comments. For one liners it is `//` and for multiline it is `/**/`.
```swift
// One line comment.
/*
Multi
line comment.
*/
```

## Variables

### Variable declaration

Declaration of variable is done with `var` keyword. The type of the variable
should be after its name and `:`, but it can be left out when it can be
determined by the compiler from the right hand side. Variable can also be just
declared and not defined, then the type is needed.

`zeroinit` keyword can be used to initialize the value to it's zero value. This
is mostly useful with arrays or higher level types.

```swift
var a = 0u64
var b:u64 = 0 // same as above
var c:bool
var d:i8 = zeroinit
```

### Constant variables

Constant variables are defined just like normal variables but use the keyword
`const`. These values have to be initialized and cannot be changed.

```cpp
const SOME_CONST = 61
const PI:f8 = 3.14159265
```

### Global variables

Global variables have to be `const`.

```cpp
const G = 9.81f32

fun calc(m1:f32, m2:f32, r:f32) -> f32 {
    return G * ((m1 * m2) / r**2)
}
```

### Arrays/matrices

Arrays and multidimensional arrays - matrices - are declared using `[]`, if a
constant is used then its a static size dimension, otherwise it's dynamic.

Matrices/arrays can be initialized using `zeroinit` or using matrix constant or 
a matrix initializer.

```swift
var arr:f64[2,] // An 2 dimensional array/matrix where the first dimension is of size 2
var arr2 = [1f32, 2.2, 3.4]
var arr3 = [42i32; 64] // Creates array of size 64 with number 42 in each element - it's static
var arr4:i8[] = [0; 8] // Created array with 8 zeroes, but the array is dynamic because of the type declaration
var arr5:i8[8] = [0; 8] // Here it's static size
var arr6:f32[,,] = [[[0; x]; y]; z]
var arr7:bool[4] = zeroinit // [false, false, false, false]
```

## Functions

What quyk supports:
- recursion
- return type deduction
- function overloading (static)
- default argument values

What is not supported:
- nested functions
- operator functions

```swift
fun foo(a:i32, b:f32, rot:bool=true) -> i32 {
    // compute
    return d
}

fun bar(arr:f32[]) // return type will be deducted by compiler (same as -> void)
{
    return
}
```

### Function calls

Function calls use c-style syntax but calls can have named arguments.

```swift
var x = foo(42i32, someval, rot=false)
bar(arr1)
```

### Generic type functions

Functions can be created as generic and a function will be created at compile
time based on the types passed in the call.

```rust
fun foo<T, U>(a:T, b:U) -> T {
    // code
}
```

The generic can also have a constraint. Constraint is just a set of types that
are similar in some way.

```rust
fun foo<T: Numeric>(a:T, b:T) -> T {
    return a * b
}
```

```cpp
foo(4u8, 6u8)
foo<u8>(4, 6)
```

#### Traits
- Numeric
- Integer
- Floating
- SignedInt
- UnsignedInt

## Macros

TODO

### Target conditional compilation

```
target x86.avx512 || x86.avx2 {
    // code
} else target arch.arm {
    // code
} else {
    // code
}
```

