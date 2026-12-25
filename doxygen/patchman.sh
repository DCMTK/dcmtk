#!/bin/sh

# Fix some Doxygen issues (still present in version 1.3.5):
# 1) remove ".ad l" statement at the beginning of each manpage
#    file to enable justified text
# 2) remove trailing whitespace (added by Doxygen 1.9.x)
# 3) remove spaces at the beginning of a line after a line break (".br"),
#    which would be shown as an additional indentation

for file in manpages/man1/*.1 ; do
  echo Patching file $file...
  sed -e "/^.ad l/d" -e "s/[[:space:]]*$//" \
      -e "/^\.br$/{" -e n -e "s/^ *//" -e "s/[[:space:]]*$//" -e "}" $file > manpage.tmp
  mv manpage.tmp $file
done
