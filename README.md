# Brainf\*\*k interpreter in C

## Building

### Dependencies
- A standard C library
- C99 compiler or later
- POSIX-compliant environment i think

### Build configuration
You can configure the build to use a different compiler, or a cross-compiler:
- CC: Defaults to `${CROSS_COMPILE}cc`, specifies which compiler the build should use.
- CFLAGS: Defaults to `-g -O2`, specifies C compiler arguments.
- CROSS\_COMPILE: Defaults to nothing, specifies cross-compiler prefix.
- LDFLAGS: Defaults to nothing, specifies linker flags.
- PREFIX: Defaults to `/usr/local`, specifies installation prefix for the interpreter.
- DESTDIR: Defaults to nothing, specifies the location of $PREFIX.

There are also two (or three I guess) targets that can be built:
- `all`: Builds both the regular and optimizing versions of the interpreter
(install target is `install`, clean target is `clean`).
- `bf`: Builds only the regular version of the interpreter.
(install target is `install-bf`, clean target is `clean-bf`).
- `bf-optimizing`: Builds only the optimizing version of the interpreter.
(install target is `install-optimizing`, clean target is `clean-optimizing`).

Examples:

- Regular build (builds `all`):
```
$ make
```

- Building only the optimizing version of the interpreter:
```
$ make bf-optimizing
```

- Cross-compiling for GNU/Linux on armhf with -O3 optimizations (builds `all`):
```
$ make CROSS_COMPILE=arm-linux-gnueabihf- CC=arm-linux-gnueabihf-gcc CFLAGS="-O3"
```

### Installation
Examples:

- Regular installation (installs `all` to /usr/local):
```
# make install
```

- Installation to /usr (installs `all`):
```
# make PREFIX=/usr install
```

- Installing only the regular version:
```
# make install-bf
```

- Installing to a custom $DESTDIR (installs both versions):
```
$ make install DESTDIR=/tmp/foo
```

## Wait, "optimizing version"?
Yep, I put too much effort into this. Basically, it translates a given program
to an intermediate representation (where multiple `+` in a row is optimized to
`i<AMOUNT OF INCREMENTATIONS IN BINARY>`, multiple `-` in a row is optimized to
`d<AMOUNT OF DECREMENTATIONS IN BINARY>`, multiple `>` in a row is optimized to
`p<AMOUNT OF INCREMENTATIONS IN BINARY>`, and multiple `<` in a row is
optimized to `m<AMOUNT OF INCREMENTATIONS IN BINARY>`).

Instructions to build the optimizing version are in the building section of this
README.
