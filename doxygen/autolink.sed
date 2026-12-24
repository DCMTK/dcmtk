# Input filter for Doxygen: Create links to the error codes (condition constants
# such as EC_Normal, SR_EC_InvalidValue or EJ_Suspension) that are mentioned in
# the comments of the header files.  Doxygen only creates links to global constants
# if they are preceded by "#" (or "::"), which does not appear in the HTML
# documentation.
#
# Only lines that start with a comment ("*", "/*" or "//") are changed, i.e. the
# source code itself is passed on unmodified.
#
# Usage: sed -f autolink.sed <header file>

\|^[[:space:]]*/\{0,1\}[*/]| {
s/\([^A-Za-z0-9_#:]\)\(\([A-Z][A-Z]*_\)*E[CJ]_[A-Za-z][A-Za-z0-9_]*\)/\1#\2/g
# Doxygen does not always create a link if the name is followed by a colon
s/#\(\([A-Z][A-Z]*_\)*E[CJ]_[A-Za-z][A-Za-z0-9_]*\):/@link \1 \1@endlink:/g
}
