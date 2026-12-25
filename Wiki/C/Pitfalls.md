# Behavior
## Implementation-Defined Behavior
### `%` operator
#### How does it work?

`a % b` satisfies this equality:

    a % b = a - I(a/b) * b

The issue is that C89 and C99 don't define `I(a/b)` in the same way.
For C99,  it's simple: `I(a/b)`  is the algebraic  quotient with  any fractional
part discarded.

   > When integers  are divided, the result  of the / operator  is the algebraic
   > quotient with any fractional part discarded.

For example, the algebraic quotient of `9 / 4` is `2.25`.
In `2.25`, the fractional part is `.25`; if we remove it, we get `2`.
So, in C99, `I(9/4)` is `2`.

For C89, it's more complex, because it distinguishes 2 cases:
`a` and `b` can be both positive, or one of them can be negative.

If `a` and  `b` are positive, then  C89 defines `I(a/b)` as  the largest integer
less than the algebraic quotient:

   > When integers are divided and the division is inexact, if both operands are
   > positive the result of the / operator  is the largest integer less than the
   > algebraic quotient

The  wording  is  different,  but  the result  is  the  same: C89  discards  the
fractional part.

OTOH, if at least one of `a` or `b` is negative, then C89 defines `I(a/b)` like so:

   > If either operand is negative, whether the  result of the / operator is the
   > largest integer  less than the  algebraic quotient or the  smallest integer
   > greater than the algebraic quotient is implementation-defined

This means  that the implementation can  decide whether it rounds  the algebraic
quotient up or down.

#### What's the name of this `%` operator
##### in C?

It's not named explicitly in the standard.

Although, the result of `a % b` has a name: the remainder.

   > the result of the % operator is the remainder

##### in Python?

It's the modulo operator.

##### in other programming languages?

It depends on the language:
<https://en.wikipedia.org/wiki/Modulo_operation#In_programming_languages>

It seems the 2 most popular algorithms are:

   - truncation (aka rounding toward 0)
   - rounding down

####
#### I'm working on a different language than C.  How does `%` work over there?

`a % b` probably satisfies the same equality as in C.  The issue is to determine
how `a / b` is handled.  Different languages might use different definitions:
<https://en.wikipedia.org/wiki/Modulo_operation#Variants_of_the_definition>

Make some test with a negative operand (just one).  If the result of `a % b` has
the same  sign as  `a`, the  fractional part of  `a / b` was  probably discarded
during the  computation; if it  has the same sign  as `b`, `a / b`  was probably
rounded down.

###
### What is the result of
#### `-8 /  5`

`-8 / 5` could evaluate to either `-1` (rounding up) or `-2` (rounding down).

This is a direct consequence of how CPUs work: some of them yield `-1` when `-8`
is divided by `5`, while others  produce `-2`.  The C89 standard simply reflects
that.

---

OTOH, in C99, `-8 / 5` always evaluates to `-1` (fractional part discarded).

####  `8 / -5`

It also contains a negative operand; so the result is the same as `-8 / 5`.

#### `-8 / -5`

It contains 2 negative signs, which cancel out.
Thus, the result is positive.

But remember that the C89 standard says that if any operand is negative, it's up
to the implementation to decide how to  round the result, while C99 discards the
fractional part.

So, in C89, the result can be `1` or `2`, while in C99 it's always `1`.

####
#### `-8 %  5`

The C89 standard does not state what `a % b` is directly.
However, whatever standard you're using, it  always gives you the guarantee that
this equality is satisfied:

    (a / b) * b + (a % b) = a
     ^---^         ^---^

From this equality, we can derive `a % b`:

    a % b = a - (a / b) * b

If we plug `a = -8` and `b = 5` into this, we get:

    -8 % 5 = -8 - (-8 / 5) * 5

Now, either your program follows the C89 standard, or a standard above.

If it follows C89, then `-8 / 5` is `-1` or `-2`.
If it's `-1`:

    -8 % 5 = -8 - (-1) * 5
           = -8 + 5
           = -3
             ^^

If it's `-2`:

    -8 % 5 = -8 - (-2) * 5
           = -8 + 10
           = 2
             ^

So, `-8 % 5` is `-3` or `2`.

OTOH, if your program follows C99 or above, `-8 % 5` is always `-3`.
Remember C99 states that `a % b` always has the same sign as `a`.

#### ` 8 % -5`

If your program follows C89, then `-8 / 5` is `-1` or `-2`.
If it's `-1`:

    8 % -5 = 8 - (-1) * (-5)
           = 8 - 5
           = 3
             ^

If it's `-2`:

    8 % -5 = 8 - (-2) * (-5)
           = 8 - 10
           = -2
             ^^

So, `8 % -5` is `3` or `-2`.

OTOH, if your program follows C99 or above, `8 % -5` is always `3`.

#### `-8 % -5`

If your program follows C89, then `-8 / -5` is `1` or `2`.
If it's `1`:

    -8 % -5 = -8 - 1 * (-5)
            = -8 + 5
            = -3
              ^^

If it's `2`:

    -8 % -5 = 8 - 2 * (-5)
            = -8 + 10
            = 2
              ^

So, `-8 % -5` is `-3` or `2`.

OTOH, if your program follows C99 or above, `-8 % -5` is always `-3`.

###
## Undefined Behavior
### Why should I avoid writing an embedded assignment expression inside a larger expression?

It might cause a UB.

Let's say the embedded assignment assigns a value into the variable `v`.
If another subexpression inside the larger expression tries to read the value of
`v`, you get a UB.  Example:
```c
    // GCC Options: -Wno-sequence-point
    #include <stdio.h>
        int
    main(void)
    {
        int a, b, c;
        a = 5;
        c = (b = a + 2) - (a = 1);
        printf("c = %d\n", c);
    }
```
    c = 6

On  our  machine,  `c`  is  assigned `6`.   This  means  that `(b = a + 2)`  is
evaluated before  `(a = 1)`.  But on  a different machine,  these subexpressions
might be  evaluated in the reverse  order; in which  case `c` would be  set with
`2`.

Instead, write the assignments separately, in their own dedicated statements:
```c
    #include <stdio.h>
        int
    main(void)
    {
        int a, b, c;
        a = 5;
        b = a + 2;
        a = 1;
        c = b - a;
        printf("c = %d\n", c);
    }
```
    c = 6

---

Same kind of issue  if you try to assign to the same  variable twice in the same
expression:
```c
    // GCC Options: -Wno-sequence-point
    #include <stdio.h>
        int
    main(void)
    {
        int a, b;
        b = (a = 2) - (a = 1);
        printf("b = %d\n", b);
    }
```
    b = 0

On our machine, `b` is assigned `0`, which is unexpected.  It should be `1` (`2 - 1`).
The issue comes from the `b` assignment which causes a similar UB.
It's possible that the execution of the two embedded assignments overlap at some
point in time, which would explain the meaningless `b`.

#### What should I make sure of before using `++`/`--` inside an expression?

Don't use it on a variable that appears more than once in an expression.

The larger expression should not depend on a particular order of evaluation.  In
particular, if you increment/decrement a variable  `i`, don't refer to that same
variable anywhere else.

Here is an example of bad usage:
```c
    // GCC Options: -Wno-sequence-point
    #include <stdio.h>
        int
    main(void)
    {
        int i, j;
        i = 2;
        j = i * i++;
        printf("j = %d\n", j);
    }
```
    j = 6

We don't know whether `i++` is evaluated before or after the multiplication.
On our machine, it's evaluated after, which is why `j` is assigned `6`.
But on another machine, it might be evaluated before; in which case `j` would be
assigned `4`.

IOW, `j = i * i++` causes a UB.

Notice how this is yet another case of an expression which simultaneously writes
to and reads from the same variable.   The first `i` subexpression reads a value
from the  `i` variable, while the  second `i++` subexpression writes  a value to
that same `i` variable.

---

Also, don't use increment  or decrement operators on a variable  that is part of
more than one argument of a function:

    while (num < 21)
    {
        printf("%10d %10d\n", num, num*num++);
                              ^^^  ^-------^
                                  ✘
    }

###
### When should I prefer a compound assignment operator over the simple `=`?

When evaluating your lvalue has a side effect.

With `v += e`, `v` is only evaluated once.
With `v = v + e`, `v` is evaluated twice.

Whether the side effect occurs once or twice might matter.
For example:

    a[i++] = a[i++] + 2;

The value of `i`  is changed as well as used elsewhere in  the statement, so the
effect of executing the statement is undefined.

To  avoid this,  you could  use `+=`  instead of  `=` so  that `a[i++]`  is only
evaluated once:

    a[i++] += 2;

##
# Pointers
## Why should I never dereference an uninitialized pointer?

    ✘
    int * ptr;
    *ptr = 123;

The second line means store the value 123 in the location to which `ptr` points.
But `ptr`, being uninitialized, has a random value, so there is no knowing where
123 will be placed.  It might go  somewhere harmless, it might overwrite data or
code, or it might cause the program to crash.

---

Similarly, don't write this:

    char * name;
    scanf("%s", name);

That would create a pointer variable  `name` holding an uninitialized pointer to
which `scanf()` will write.

Instead, write:

    char name[123];
    scanf("%s", name);

When passed as  an argument to a  function, `name` converts to a  pointer to its
first element,  so `scanf()` receives  the same  type (`char *` in  both cases).
But this time the pointer points to memory you own.

## Why should I never assign a `const` pointer to a non-`const` pointer?

It's not safe.  You could use the new pointer to alter `const` data:
```c
// GCC Options: -Wno-discarded-qualifiers -O0
 #include <stdio.h>

    int
main(void)
{
    int x = 1;
    const int y = 2;

    int * p1 = &x;
    const int * p2 = &y;

    // ✘
    p1 = p2;
    *p1 = 3;

    printf("y = %d\n", y);
    return 0;
}
```
    y = 3

`y` was declared as constant.  It should be `2`, not `3`.

---

The reverse is OK.  You can assign a non-`constant` pointer to a `constant` one:
```c
// GCC Options: -Wno-unused-but-set-variable -Wno-discarded-qualifiers
 #include <stdio.h>
    int
main(void)
{
    int x = 1;
    const int y = 2;

    int * p1;
    int * p2;

    p1 = &x;
    p2 = &y;

    // ✔
    p2 = p1;
    *p2 = 3;

    printf("x = %d\n", x);
    return 0;
}
```
    x = 3

You changed `x` (from `1` to `3`), but it's OK.  It was not declared as `constant`.

Although, it's no longer safe if you go to two levels of indirection:
```c
// GCC Options: -O0 -Wno-incompatible-pointer-types
 #include <stdio.h>
    int
main(void)
{
    int * p1;
    const int ** pp2;
    const int n = 1;

    // ✘
    pp2 = &p1;
    *pp2 = &n;
    *p1 = 2;

    printf("n = %d\n", n);
    return 0;
}
```
    n = 2

`n` was declared as constant.  It should be `1`, not `2`.

