# Input filter for Doxygen: Create links to the error codes (condition constants
# such as EC_Normal, SR_EC_InvalidValue or EJ_Suspension) that are mentioned in
# the comments of the header files.  Doxygen only creates links to global constants
# if they are preceded by "#" (or "::"), which does not appear in the HTML
# documentation.
#
# Links are also created to groups of flags (e.g. DSRTypes::RF_xxx or CIF_xxx).  This
# requires an anchor in the description of the group (e.g. DSRTypes_RF_xxx or CIF_xxx).
#
# Only lines that start with a comment ("*", "/*" or "//") are changed, i.e. the
# source code itself is passed on unmodified.
#
# Usage: sed -f autolink.sed <header file>

\|^[[:space:]]*/\{0,1\}[*/]| {
s/\([^A-Za-z0-9_#:]\)\(\([A-Z][A-Z]*_\)*E[CJ]_[A-Za-z][A-Za-z0-9_]*\)/\1#\2/g
# Doxygen does not always create a link if the name is followed by a colon
s/#\(\([A-Z][A-Z]*_\)*E[CJ]_[A-Za-z][A-Za-z0-9_]*\):/@link \1 \1@endlink:/g
# create links to the groups of flags, using the anchor in the respective class
s/\([A-Z][A-Za-z0-9]*\)::\([A-Z][A-Z]_xxx\)/@ref \1_\2 "\1::\2"/g
/@anchor/!s/\([^A-Za-z0-9_]\)\(CIF_xxx\)/\1@ref \2/g
/@anchor/!s/\([^A-Za-z0-9_]\)\(UID_[A-Z]*_xxx\)/\1@ref \2/g
}
