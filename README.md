# vec

A small C library providing basic 2D vector operations: arithmetic, dot/cross products, length, normalization, angle, and rotation.

## Building

```sh
make
```

This produces a static library `libvec.a`.

## Tests

Run:

```sh
make test
```

## Installing

```sh
make install PREFIX=/your/install/path
```

## Usage

```c
#include "vec.h"

int main(void) {
    vec v = vec_new(1.0f, 2.0f);
    vec u = vec_new(-1.0f, 0.5f);

    vec sum = vec_add(v, u);
    (void)sum;

    return 0;
}
```