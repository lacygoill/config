# Warning: ANY script in this directory will be automatically sourced.  Even if it's inside a subdirectory.

    $ mkdir -p ~/.config/vim/plugin/foo/bar/ && \
      echo 'let g:set_from_vim_plugin = 1' >>~/.config/vim/plugin/foo/bar/baz.vim

    $ vim
    :echo set_from_vim_plugin
    1˜

So, do NOT try to lazy-load anything from this directory.
Use `autoload/` instead.

##
# Purpose
## When should I use this directory instead of `~/.config/vim/after/plugin/`?

Use it by default.
Use `~/.config/vim/after/plugin/` only if you have to.

Theory:

Plugin authors  write their plugin thinking  that the user will  configure it in
their vimrc.  And `~/.config/vim/plugin/` is the closest script directory to the vimrc.

Indeed,  in  the   chronological  order  in  which  the   scripts  are  sourced,
`~/.config/vim/plugin` is  closer to  the vimrc than  `~/.config/vim/after/plugin/`.  Besides,
both the vimrc and `~/.config/vim/plugin/` are sourced *before* any third-party plugin.

---

Practice:

A plugin often inspects some variable to determine how it's going to install its
interface.  So, you need  to make sure that it exists  *before* the interface of
the plugin is sourced.

## Can I use this directory to disable some keys?

No.

Use `~/.config/vim/after/plugin/nop.vim`.
The `after/` directory is more reliable.

##
# Guard
## Why should I write guards in the scripts of this directory?

   1. they shouldn't be sourced twice by accident

   2. they shouldn't be sourced if the plugin they configure has been disabled
      while we debug some issue (`$ vim -Nu /tmp/vimrc`)

## Which template should I follow?

       don't source the script twice
       v--------------v
    if exists('loaded') || stridx(&rtp, 'vim-...') == -1
                           ^---------------------------^
                           source it only if the plugin is enabled
        finish
    endif
    var loaded = true

Note that the  name of the plugin  does not necessarily begin  with 'vim-', it's
just  a widely  adopted convention.   Adapt the  template to  the plugin  you're
working on.

##
# Misc
## Must I avoid a conflict between a filename here, and a filename in a third-party plugin?

No.

For example, if you have the scripts:

                      the example uses `~/.config/vim/after/plugin/`, but it applies equally well to `~/.config/vim/plugin/`
                      v----v
        ~/.config/vim/after/plugin/abolish.vim
        ~/.config/vim/pack/mine/opt/abolish/plugin/abolish.vim

Even though they have the same name, they will be both sourced.

## Can I use `<unique>` if I install a mapping in one of the scripts in this directory?

No.

Consider the scripts here as an extension of your `vimrc`.

`<unique>` is for a plugin author who  doesn't want to overwrite the mappings of
their users. `~/.config/vim/plugin/` is not the directory of a third-party plugin, it's
the directory of a user (you).

You never use `<unique>` in your `vimrc`,  so be consistent and don't do it here
either.

---

In `~/.config/vim/after/plugin/`, there's another reason not to use it:
you want to have the last word on some mappings.
If you  use `<unique>`  in one  of your  mapping, and  a third-party  plugin has
already installed another mapping using the same key, your mapping will fail and
raise an error.
