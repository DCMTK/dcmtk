#!/bin/sh

# Create a Graphviz file with the dependencies between the DCMTK modules
# (moddeps.dot) as well as two HTML tables with the groups of modules
# (moddeps_groups.html) and the external libraries (moddeps_libs.html) in the
# current directory.  The dependencies are determined from the calls of
# DCMTK_ADD_LIBRARY(), DCMTK_TARGET_LINK_MODULES() and
# DCMTK_TARGET_LINK_LIBRARIES() in the CMakeLists.txt files of the modules.
# For modules without a library, the dependencies of their programs are used.
# Dependencies that are implied by other (indirect) dependencies are omitted.
# The groups of modules, notes on modules and the names of the external
# libraries are read from moddeps.txt.  The same is done by moddeps.cmake for
# the CMake build system.
#
# Usage: moddeps.sh <source directory> <module> ...

srcdir=$1
shift

for module in "$@" ; do
  if test -d "$srcdir/$module" ; then
    find "$srcdir/$module" -name CMakeLists.txt | sed -e "s|^|$module	|"
  fi
done | LC_ALL=C awk -F '	' -v config="$srcdir/doxygen/moddeps.txt" '
BEGIN {
  # read the groups of modules and the names of the external libraries
  while ((getline line < config) > 0) {
    if (line ~ /^group[ \t]/) {
      sub(/^group[ \t]+/, "", line)
      color = line
      sub(/[ \t].*/, "", color)
      sub(/^[^ \t]+[ \t]+/, "", line)
      name = line
      sub(/:.*/, "", name)
      sub(/^[^:]*:/, "", line)
      groupcolor[++numgroups] = color
      groupname[numgroups] = name
      n = split(line, args, /[ \t]+/)
      for (i = 1; i <= n; i++)
        if (args[i] != "")
          modulegroup[args[i]] = numgroups
    } else if (line ~ /^note[ \t]/) {
      sub(/^note[ \t]+/, "", line)
      notemodule[++numnotes] = line
      sub(/[ \t].*/, "", notemodule[numnotes])
      sub(/^[^ \t]+[ \t]+/, "", line)
      notetext[numnotes] = line
    } else if (line ~ /^library[ \t]/) {
      sub(/^library[ \t]+/, "", line)
      var = line
      sub(/[ \t].*/, "", var)
      sub(/^[^ \t]+[ \t]+/, "", line)
      libname[var] = line
    }
  }
  close(config)
}
{
  # read the file, remove comments and join the lines
  content = ""
  while ((getline line < $2) > 0) {
    sub(/#.*/, "", line)
    content = content " " line
  }
  close($2)
  if ($2 ~ /\/apps\/CMakeLists\.txt$/)
    hasprograms[$1] = 1
  rest = content
  while (match(rest, /DCMTK_ADD_LIBRARY\([ \t]*[A-Za-z0-9_]+/)) {
    lib = substr(rest, RSTART, RLENGTH)
    sub(/^DCMTK_ADD_LIBRARY\([ \t]*/, "", lib)
    libmodule[lib] = $1
    haslibrary[$1] = 1
    modules[$1] = 1
    rest = substr(rest, RSTART + RLENGTH)
  }
  rest = content
  while (match(rest, /DCMTK_TARGET_LINK_(MODULES|LIBRARIES)\([^)]*\)/)) {
    calls[++numcalls] = substr(rest, RSTART + 18, RLENGTH - 19)
    callmodule[numcalls] = $1
    rest = substr(rest, RSTART + RLENGTH)
  }
}
END {
  # determine the direct dependencies of the modules
  for (i = 1; i <= numcalls; i++) {
    n = split(calls[i], args, /[ \t(]+/)
    target = ""
    for (j = 2; j <= n; j++) {
      if (args[j] != "") {
        if (target == "") {
          # call for a library or for a program of a module without library
          if (args[j] in libmodule)
            target = libmodule[args[j]]
          else if (!(callmodule[i] in haslibrary))
            target = callmodule[i]
          else
            break
          modules[target] = 1
        } else if (args[1] == "MODULES") {
          # ignore other libraries
          if ((args[j] in libmodule) && (libmodule[args[j]] != target)) {
            depends[target, libmodule[args[j]]] = 1
            reaches[target, libmodule[args[j]]] = 1
          }
        } else if (args[j] ~ /^\$\{[A-Za-z0-9_]+\}$/) {
          var = substr(args[j], 3, length(args[j]) - 3)
          if (var in libname) {
            uses[libname[var], target] = 1
            used[var] = 1
          }
        }
      }
    }
  }
  # sort the modules by name
  for (m in modules) {
    for (j = ++nummodules; (j > 1) && (sorted[j - 1] > m); j--)
      sorted[j] = sorted[j - 1]
    sorted[j] = m
  }
  # determine all direct and indirect dependencies
  for (k = 1; k <= nummodules; k++)
    for (i = 1; i <= nummodules; i++)
      if ((sorted[i], sorted[k]) in reaches)
        for (j = 1; j <= nummodules; j++)
          if ((sorted[k], sorted[j]) in reaches)
            reaches[sorted[i], sorted[j]] = 1
  # output the direct dependencies (except for implied ones) and the modules,
  # in this order since it results in fewer edge crossings in the graph
  # (with a transparent background and colors that are suitable for both the
  # light and the dark mode, like the graphs created by Doxygen)
  file = "moddeps.dot"
  print "digraph moddeps" > file
  print "{" > file
  print "  bgcolor=transparent;" > file
  print "  node [shape=box, style=filled, fillcolor=white, color=gray50, fontname=Helvetica, fontsize=10, height=0.2, width=0.4];" > file
  print "  edge [color=steelblue, arrowsize=0.6];" > file
  for (i = 1; i <= nummodules; i++) {
    for (j = 1; j <= nummodules; j++) {
      if ((sorted[i], sorted[j]) in depends) {
        implied = 0
        for (k = 1; k <= nummodules; k++)
          if ((k != j) && ((sorted[i], sorted[k]) in depends) && ((sorted[k], sorted[j]) in reaches))
            implied = 1
        if (!implied)
          print "  " sorted[i] " -> " sorted[j] ";" > file
      }
    }
  }
  for (i = 1; i <= nummodules; i++) {
    # modules with command line tools are shown with a thicker border
    border = (sorted[i] in hasprograms) ? "penwidth=1.75, " : ""
    color = (sorted[i] in modulegroup) ? groupcolor[modulegroup[sorted[i]]] : "white"
    # the tooltip shows the group of the module and the note on it (if any)
    tooltip = (sorted[i] in modulegroup) ? groupname[modulegroup[sorted[i]]] : "Other modules"
    if (sorted[i] in hasprograms)
      tooltip = tooltip ", with command line tools"
    for (n = 1; n <= numnotes; n++)
      if (notemodule[n] == sorted[i])
        tooltip = tooltip ((tooltip ~ /\.$/) ? " " : ". ") notetext[n]
    gsub(/"/, "\047", tooltip)
    print "  " sorted[i] " [" border "fillcolor=\"" color "\", tooltip=\"" tooltip "\", URL=\"\\ref mod_" sorted[i] "\"];" > file
  }
  print "}" > file
  close(file)
  # determine the numbers of the notes (for the modules and libraries shown)
  number = 0
  for (n = 1; n <= numnotes; n++)
    if (notemodule[n] in modules)
      notemarker[notemodule[n]] = "<sup>" (++number) ")</sup>"
  for (n = 1; n <= numnotes; n++)
    if (notemodule[n] in used)
      notemarker[libname[notemodule[n]]] = "<sup>" (++number) ")</sup>"
  # output the table with the groups of modules (and the modules not listed)
  file = "moddeps_groups.html"
  print "<div>" > file
  print "<table class=\"doxtable\">" > file
  print "<tr><th>Group</th><th>Modules</th></tr>" > file
  groupcolor[0] = "white"
  groupname[0] = "Other modules"
  for (g = 1; g <= numgroups + 1; g++) {
    group = (g <= numgroups) ? g : 0
    list = ""
    for (i = 1; i <= nummodules; i++)
      if ((sorted[i] in modulegroup) ? (modulegroup[sorted[i]] == group) : (group == 0))
        list = list ((list == "") ? "" : ", ") "<a href=\"mod_" sorted[i] ".html\">" sorted[i] "</a>" notemarker[sorted[i]]
    if (list != "")
      print "<tr><td style=\"background-color:" groupcolor[group] "; color:black\">" groupname[group] "</td><td>" list "</td></tr>" > file
  }
  print "</table>" > file
  for (n = 1; n <= numnotes; n++)
    if (notemodule[n] in modules)
      print "<p>" notemarker[notemodule[n]] notetext[n] "</p>" > file
  print "</div>" > file
  close(file)
  # output the table with the external libraries (sorted by name)
  for (var in libname) {
    if (!(libname[var] in seen)) {
      seen[libname[var]] = 1
      for (j = ++numlibs; (j > 1) && (tolower(libs[j - 1]) > tolower(libname[var])); j--)
        libs[j] = libs[j - 1]
      libs[j] = libname[var]
    }
  }
  file = "moddeps_libs.html"
  print "<div>" > file
  print "<table class=\"doxtable\">" > file
  print "<tr><th>External library</th><th>Used by</th></tr>" > file
  for (l = 1; l <= numlibs; l++) {
    list = ""
    for (i = 1; i <= nummodules; i++)
      if ((libs[l], sorted[i]) in uses)
        list = list ((list == "") ? "" : ", ") "<a href=\"mod_" sorted[i] ".html\">" sorted[i] "</a>"
    if (list != "")
      print "<tr><td>" libs[l] notemarker[libs[l]] "</td><td>" list "</td></tr>" > file
  }
  print "</table>" > file
  for (n = 1; n <= numnotes; n++)
    if (notemodule[n] in used)
      print "<p>" notemarker[libname[notemodule[n]]] notetext[n] "</p>" > file
  print "</div>" > file
  close(file)
}'
