COMBO_ENABLE = yes
TAP_DANCE_ENABLE = yes
# These two override the keyboard-level "no"
EXTRAKEY_ENABLE = yes
MOUSEKEY_ENABLE = yes

# Marks a half as left or right: qmk compile -kb totem -km default -e HAND=left
ifeq ($(strip $(HAND)), left)
    OPT_DEFS += -DINIT_EE_HANDS_LEFT
else ifeq ($(strip $(HAND)), right)
    OPT_DEFS += -DINIT_EE_HANDS_RIGHT
endif
