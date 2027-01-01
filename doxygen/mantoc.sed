# Input filter for Doxygen: Add a table of contents to the HTML version of the man
# pages.  This is not done for short pages, i.e. if there is no section OPTIONS.
# The table of contents is added to an existing line, so that the line numbers in
# the warnings of Doxygen remain correct.
#
# Usage: sed -f mantoc.sed <man page>

# read the whole file into the pattern space
:read
$!{
N
b read
}
/\n\\section [a-z0-9_]* OPTIONS/s/\n\\endif/& \\tableofcontents{HTML:1}/
