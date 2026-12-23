# SplashOS: the settings of the look that GNOME's schemas do not have
install_data('com.splashos.desktop.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas')
gnome.post_install(glib_compile_schemas: true)
