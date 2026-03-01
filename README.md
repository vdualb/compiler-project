## Compiler project

A compiler for a language with the following features:
- Binary integer operations: addition, subtraction, multiplication, and division.
- - Example: `2 + 2*2 - 4*5/4`
- Define integer variables.
- - Example: `var i = 4*5/4;`
- C++ style comments.
- - Example: `// some comment`
- Print integer expressions.
- - Example: `print 10;`

Full program example:
```csharp
var a = 2 + 2*2 - 4*5/4; // 1
var b = 4*5/4; // 5
// some comment
print a + b; // 6
```
Emitted C code:
```c
#include <stdio.h>

int main() {
    int a = ((2+(2*2))-((4*5)/4));
    int b = ((4*5)/4);
    printf("%d\n", (a+b));
}
```

## Build and run
```sh
meson setup build
meson compile -C build/ && build/src/compiler_project test.in test.c
```