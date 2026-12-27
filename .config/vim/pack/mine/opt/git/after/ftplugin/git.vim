vim9script

import autoload 'fold/foldtext.vim'

# Rationale:{{{
#
# It is handy to fold the output of a command such as:
#
#     $ git log -L 97,98:file
#}}}
# Why should I *not* return `1` instead of `'='`?{{{
#
# It  would   cause  a  gitcommit  buffer   to  be  folded,  which   would  make
# `gitcommit#ReadMessage()` initially remove more lines than intended:
#
#     execute 'silent! keepjumps :1;/^' .. PAT .. '/ call deletebufline("%", line(".") - 1)'
#
# And now, because  of that, when you would cycle  to another message, `:delete`
# would fail to remove the old message because `PAT` could not be found anymore.
# As  a result,  every time  you would  cycle to  another message,  it would  be
# *appended* to the existing message(s) instead of replacing it/them.
#}}}
&l:foldexpr = "getline(v:lnum) =~ '^commit' ? '>1' : '='"
&l:foldmethod = 'expr'
&l:foldtext = 'foldtext.Get()'

b:undo_ftplugin = (get(b:, 'undo_ftplugin') ?? 'execute')
    .. '| set foldmethod< foldexpr< foldtext<'
