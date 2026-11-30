# Automatic OS mode (src/os_mode.c): only on the half that holds the Bluetooth profiles
# (the left/central half); the right half has no profiles.
if(CONFIG_ZMK_BLE AND ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
  target_sources(app PRIVATE src/os_mode.c)
endif()

# ACCENT light (src/accent_led.c): only on the half that sees the layers (the
# left/central half); it sends the RGB commands to the right half too.
if(CONFIG_ZMK_RGB_UNDERGLOW AND ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
  target_sources(app PRIVATE src/accent_led.c)
endif()
