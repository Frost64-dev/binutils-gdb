#source: link.s
#source: link2.s
#as:
#ld: -Ttext=0xf0000000 -Tdata=0xf0010000
#objdump: -s -j .data
#name: Frost64 linking of data

.*: +file format elf64-frost64

Contents of section \.data:
 f0010000 730000f0 00000000 690000f0 00000000  s\.\.\.\.\.\.\.i\.\.\.\.\.\.\.
 f0010010 6300ffff 000000f0 00000000 e4fffeff  c\.\.\.\.\.\.\.\.\.\.\.\.\.\.\.
 f0010020 140001f0 1200f2ff 12ef               \.\.\.\.\.\.\.\.\.\. *
