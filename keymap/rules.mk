# Encoder enabled
ENCODER_MAP_ENABLE = yes

# VIA (keymap/macro editing via usevia.app) + raw HID for per-key LED control
VIA_ENABLE = yes

# USB-MIDI: SysEx control path for Web MIDI (works on Android Chrome, unlike WebHID)
MIDI_ENABLE = yes

ifeq ($(OLED_MODE),lifegame)
OPT_DEFS += -DORBA_OLED_LIFE_GAME
ANALOG_DRIVER_REQUIRED = yes
else ifeq ($(OLED_MODE),langton-ant)
OPT_DEFS += -DORBA_OLED_LANGTON_ANT -DORBA_LANGTON_ANT_COUNT=$(LANGTON_ANT_COUNT)
else ifeq ($(OLED_MODE),gif)
OPT_DEFS += -DORBA_OLED_GIF
else ifneq ($(strip $(OLED_MODE)),)
$(error Unsupported OLED_MODE '$(OLED_MODE)'; use lifegame, gif, or langton-ant)
endif
