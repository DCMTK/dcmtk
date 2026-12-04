#!/bin/sh

# Fix some Doxygen issues (still present in version 1.3.5):
# 1) remove ".ad l" statement at the beginning of each manpage
#    file to enable justified text
# 2) remove trailing whitespace (added by Doxygen 1.9.x)

for file in manpages/man1/*.1 ; do
  echo Patching file $file...
  sed -e "/^.ad l/d" -e "s/[[:space:]]*$//" $file > manpage.tmp
  mv manpage.tmp $file
done
