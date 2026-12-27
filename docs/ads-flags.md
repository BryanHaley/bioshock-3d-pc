# ADS 1.2 flags, tried one at a time

Each flag is added by itself to the usual ones on a few samples of ours; "tried" says what changed in the object: code, data or only names and notes. "No change in these samples" is not "never changes code". The game was built with -O2 -Ospace -cpu ARM7TDMI -apcs /ropi/interwork (found by trial).

Usual flags: armcc `-O2 -cpu ARM7TDMI -apcs /interwork` (3844 bytes); tcc `-O2 -cpu ARM7TDMI -apcs /interwork` (2440 bytes); armcpp `-O2 -cpu ARM7TDMI -apcs /interwork` (576 bytes); tcpp `-O2 -cpu ARM7TDMI -apcs /interwork` (356 bytes)

code N = other code, N bytes of it; data = only data or notes differ; - = nothing changed in these samples.

| flag | armcc | tcc | armcpp | tcpp | what it is |
|---|---|---|---|---|---|
| `-O0` | code 4768 | code 2760 | code 824 | code 500 | minimum optimization |
| `-O1` | code 4112 | code 2480 | code 692 | code 428 | restricted, for debugging |
| `-O2` | - | - | - | - | maximum optimization |
| `-Ospace` | - | - | - | - | smaller code; the default |
| `-Otime` | code 4156 | code 2560 | code 688 | code 412 | faster code |
| `-Ono_autoinline` | code 3844 | code 2440 | code 580 | code 364 |  |
| `-Oautoinline` | data | data | data | data |  |
| `-Oinline` | - | - | - | - |  |
| `-Ono_inline` | code 3844 | code 2440 | code 748 | code 476 |  |
| `-Ono_data_reorder` | data | data | data | data |  |
| `-Odata_reorder` | data | data | data | data |  |
| `-apcs /interwork` | - | - | - | - | returns with bx |
| `-apcs /nointerwork` | code 3680 | code 2248 | code 552 | code 324 |  |
| `-apcs /ropi` | code 3900 | code 2480 | code 600 | code 372 | constants and code by offsets from pc |
| `-apcs /noropi` | - | - | - | - |  |
| `-apcs /rwpi` | data | data | data | data | data by offsets from r9 |
| `-apcs /norwpi` | - | - | - | - |  |
| `-apcs /swstackcheck` | code 4196 | code 2824 | code 624 | code 412 |  |
| `-apcs /noswstackcheck` | - | - | - | - |  |
| `-apcs /ropi/interwork` | code 3900 | code 2480 | code 600 | code 372 | as BREW modules are built |
| `-apcs /ropi/rwpi/interwork` | code 3900 | code 2480 | code 600 | code 372 |  |
| `-cpu ARM7TDMI` | - | - | - | - |  |
| `-cpu ARM9TDMI` | code 3844 | code 2440 | code 576 | data |  |
| `-cpu ARM920T` | code 3844 | code 2440 | code 576 | data |  |
| `-cpu ARM926EJ-S` | code 3644 | code 2228 | code 548 | code 320 |  |
| `-cpu ARM10TDMI` | code 3644 | code 2228 | code 548 | code 320 |  |
| `-cpu StrongARM1` | refused | refused | refused | refused |  |
| `-cpu XScale` | code 3644 | code 2228 | code 548 | code 320 |  |
| `-cpu 4` | refused | refused | refused | refused |  |
| `-cpu 4T` | data | data | data | data |  |
| `-cpu 5TE` | code 3644 | code 2228 | code 548 | code 320 |  |
| `-fpu none` | data | data | data | data |  |
| `-fpu softvfp` | - | - | - | - |  |
| `-fpu vfp` | data | refused | data | refused |  |
| `-fpu fpa` | data | refused | data | refused |  |
| `-fpu softfpa` | data | data | data | data |  |
| `-g` | data | data | data | data | debugging tables |
| `-g+` | data | data | data | data |  |
| `-g-` | - | - | - | - |  |
| `-littleend` | - | - | - | - |  |
| `-bigend` | code 3844 | code 2440 | code 576 | code 356 |  |
| `-zo` | code 3868 | code 2528 | code 584 | code 380 | a section for each function |
| `-zc` | data | data | data | data | char has a sign |
| `-zas4` | code 3848 | code 2444 | data | data | structures aligned to 4 |
| `-zas1` | - | - | - | - |  |
| `-zap0` | refused | refused | refused | refused |  |
| `-zap1` | refused | refused | refused | refused |  |
| `-zt` | refused | refused | refused | refused |  |
| `-split_ldm` | code 3908 | code 2464 | code 584 | code 356 | fewer registers in one ldm or stm |
| `-memaccess -L41` | data | data | data | data |  |
| `-memaccess -S22` | code 3896 | code 2464 | data | data |  |
| `-fy` | data | data | data | data | every enum is an int |
| `-fk` | data | data | data | data |  |
| `-ansi` | - | - | refused | refused |  |
| `-strict` | data | data | data | data |  |
| `-ansic` | - | - | refused | refused |  |
| `-auto_float_constants` | data | data | data | data |  |
| `-Wx` | data | data | data | data |  |
| `-depend x.d` | data | data | data | data | only messages or files |

## armlink

| flag | what it did | bytes | what it is |
|---|---|---|---|
| `-ro-base 0x10000` | changes the program | 11120 | where code goes |
| `-rw-base 0x40000` | changes the program | 11120 | where data goes |
| `-ropi` | changes the program | 11140 | code may be anywhere |
| `-rwpi` | rejected here |  | data may be anywhere |
| `-ropi -rwpi` | rejected here |  |  |
| `-split` | changes the program | 11152 |  |
| `-first a.o(.text)` | no change in this program | 11120 |  |
| `-entry main` | changes the program | 11120 |  |
| `-partial` | changes the program | 2084 | an object again |
| `-reloc` | changes the program | 11332 | keeps a list of places to correct: BREW modules |
| `-remove` | no change in this program | 11120 | drops what nobody uses |
| `-noremove` | changes the program | 11232 |  |
| `-noscanlib` | rejected here |  | no library |
| `-nodebug` | changes the program | 4132 |  |
| `-locals` | no change in this program | 11120 |  |
| `-nolocals` | changes the program | 9684 |  |
| `-inline` | rejected here |  |  |
| `-map` | no change in this program | 11120 | only a listing |
| `-symbols` | no change in this program | 11120 | only a listing |
