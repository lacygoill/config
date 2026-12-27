// Purpose: mismatched floating-point conversions
// GCC Options: -w
// Reference: page 124 (paper) / 153 (ebook)

#include <stdio.h>

    int
main(void)
{
    float n1 = 3.0;
    double n2 = 3.0;
    long n3 = 2000000000;
    long n4 = 1234567890;

    printf("%.1e %.1e %.1e %.1e\n", n1, n2, n3, n4);
    printf("%ld %ld\n", n3, n4);
    printf("%ld %ld %ld %ld\n", n1, n2, n3, n4);
    //     3.0e+00 3.0e+00 0.0e+00 2.5e+214
    //     2000000000 1234567890
    //     2000000000 1234567890 0 0
    // On the first line, why is `n3` printed as `0.0e+00`?  And why is `n4` printed as `2.5e+214`? {{{
    //
    // Arguments  are passed  in two  separate sets  of CPU  registers: one  for
    // integers and one for floating-point numbers.
    //
    // `printf()` doesn't know  what you actually passed.  It  trusts the format
    // string, so four `%.1e`s make it read four floating-point registers:
    //
    //    1. Floating-point register 1 → `3.0` (`n1`)
    //    2. Floating-point register 2 → `3.0` (`n2`)
    //    3. Floating-point register 3 → never set, happens to hold `0`
    //    4. Floating-point register 4 → never set, happens to hold `2.5e+214`
    //
    // `n3` and `n4` sit in the integer registers, which `printf()` never looks at.
    //}}}
    // On the third line, why are `n1` and `n2` printed as `n3` and `n4`?  And why are `n3` and `n4` printed as 0?{{{
    //
    // Same thing. `printf()`  trusts the format string, so four  `%ld`s make it
    // read four integer registers:
    //
    //    1. Integer register 1 → `2000000000` (`n3`)
    //    2. Integer register 2 → `1234567890` (`n4`)
    //    3. Integer register 3 → never set, happens to hold `0`
    //    4. Integer register 4 → never set, happens to hold `0`
    //
    // `n1` and `n2` sit in the floating-point registers, which `printf()` never looks at.
    //}}}

    return 0;
}
