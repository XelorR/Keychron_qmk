COMBO_ENABLE         = yes
TAP_DANCE_ENABLE     = yes
CAPS_WORD_ENABLE     = yes
KEY_OVERRIDE_ENABLE  = yes
MOUSEKEY_ENABLE      = yes
EXTRAKEY_ENABLE      = yes
ENCODER_MAP_ENABLE   = yes
DEFERRED_EXEC_ENABLE = yes  # mouse jiggler
SRC += jiggler.c
RGB_MATRIX_CUSTOM_USER = yes  # layer indicator effect (rgb_matrix_user.inc)

# Static keymap: layers, combos, tap dances and encoder map live in firmware.
# VIA dynamic keymap would override layers from EEPROM, so keep it off.
VIA_ENABLE = no
