#as:
#ld: -Ttext=0x1000 --defsym sym1=0x100 --defsym sym2=0x10000 --defsym sym3=0x100000000
#name: Frost64 overflow
#error_output: overflow.l
