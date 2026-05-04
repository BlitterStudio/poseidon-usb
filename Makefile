# SPDX-License-Identifier: APL-1.1
SHELL := /bin/sh
MAKEFLAGS += --no-builtin-rules --no-builtin-variables
.SUFFIXES:
.DELETE_ON_ERROR:

PATH := /opt/m68k-amigaos/bin:$(PATH)

PYTHON ?= python3
SFDC ?= sfdc
CC ?= m68k-amigaos-gcc
STRIP ?= m68k-amigaos-strip
NM ?= m68k-amigaos-nm
LHA ?= lha
FLEXCAT ?= flexcat
ILBMTOICON ?= ilbmtoicon

BUILD_DIR ?= build
SDK_DIR := $(BUILD_DIR)/sdk
OS3_DIR := $(BUILD_DIR)/os3
OS3_C_DIR := $(OS3_DIR)/C
OS3_LIBS_DIR := $(OS3_DIR)/Libs
OS3_PREFS_DIR := $(OS3_DIR)/Prefs
OS3_ENVARC_SYS_DIR := $(OS3_PREFS_DIR)/Env-Archive/SYS
OS3_LOCALE_DIR := $(OS3_DIR)/Locale
OS3_CATALOGS_DIR := $(OS3_LOCALE_DIR)/Catalogs
OS3_STORAGE_DOSDRIVERS_DIR := $(OS3_DIR)/Storage/DOSDrivers
OS3_POSEIDON_DIR := $(OS3_DIR)/poseidon
OS3_POSEIDON_OBJ_DIR := $(OS3_POSEIDON_DIR)/obj
OS3_POSEIDON_GEN_DIR := $(OS3_POSEIDON_DIR)/generated
OS3_POSEIDON_LIBDEFS := $(OS3_POSEIDON_GEN_DIR)/poseidon_libdefs.h
OS3_POSEIDON_LIBRARY := $(OS3_LIBS_DIR)/poseidon.library
OS3_TRIDENT_DIR := $(OS3_DIR)/trident
OS3_TRIDENT_OBJ_DIR := $(OS3_TRIDENT_DIR)/obj
OS3_TRIDENT_GEN_DIR := $(OS3_TRIDENT_DIR)/generated
OS3_TRIDENT_STRINGS := $(OS3_TRIDENT_GEN_DIR)/strings.h
OS3_TRIDENT := $(OS3_PREFS_DIR)/Trident
OS3_PS3EYE_DIR := $(OS3_DIR)/ps3eye
OS3_PS3EYE_OBJ_DIR := $(OS3_PS3EYE_DIR)/obj
OS3_PS3EYE_OBJECTS := \
	$(OS3_PS3EYE_OBJ_DIR)/ps3eye.o \
	$(OS3_PS3EYE_OBJ_DIR)/AROS640_pure.o \
	$(OS3_PS3EYE_OBJ_DIR)/AROS320_pure.o \
	$(OS3_PS3EYE_OBJ_DIR)/mui_bases.o
OS3_TRIDENT_ICON := $(OS3_PREFS_DIR)/Trident.info
OS3_DEFAULT_PSD_ICON := $(OS3_ENVARC_SYS_DIR)/def_PSD.info
OS3_INSTALL_ENGLISH_ICON := $(OS3_DIR)/Install_English.info
OS3_INSTALLDATA_ICON := $(OS3_DIR)/InstallData.info
OS3_PSD_ROMTAG_ICON := $(OS3_DIR)/PsdRomTag.info
OS3_UMSD_ICON := $(OS3_STORAGE_DOSDRIVERS_DIR)/UMSD.info
OS3_UPAR_ICON := $(OS3_STORAGE_DOSDRIVERS_DIR)/UPAR.info
OS3_CLASSES_DIR := $(OS3_DIR)/Classes/USB
OS3_CLASS_OBJ_DIR := $(OS3_CLASSES_DIR)/obj
OS3_CLASS_GEN_DIR := $(OS3_CLASSES_DIR)/generated
OS3_CLASS_SUPPORT_OBJ_DIR := $(OS3_DIR)/class_support/obj
OS3_CLASS_SUPPORT_OBJECTS := \
	$(OS3_CLASS_SUPPORT_OBJ_DIR)/mui_bases.o \
	$(OS3_CLASS_SUPPORT_OBJ_DIR)/mui_varargs.o \
	$(OS3_CLASS_SUPPORT_OBJ_DIR)/debug_stubs.o
OS3_PACKAGE_ROOT := $(OS3_DIR)/package/Poseidon
OS3_INSTALLDATA_DIR := $(OS3_PACKAGE_ROOT)/InstallData
OS3_PACKAGE_STAMP := $(OS3_DIR)/package/.stamp
OS3_PACKAGE_ARCHIVE := $(OS3_DIR)/package/Poseidon.lha
OLD_POSEIDON_RELEASE ?=
ifneq ($(filter clean distclean help,$(MAKECMDGOALS)),)
HEADER_DIGEST := skip
else
HEADER_DIGEST := $(shell find include -type f ! -name .DS_Store -print | LC_ALL=C sort | while IFS= read -r file; do cksum "$$file"; done | cksum | awk '{print $$1 "-" $$2}')
endif
SDK_HEADER_STAMP := $(SDK_DIR)/.headers.$(HEADER_DIGEST).stamp
SDK_STAMPS := $(SDK_DIR)/.poseidon-sdk.stamp $(SDK_DIR)/.usbclass-sdk.stamp

SHELLCOMMANDS := \
	AddUSBClasses \
	AddUSBHardware \
	PsdDevLister \
	PsdErrorlog \
	PsdStackLoader

SHELLAPPS := \
	DRadioTool \
	PencamTool \
	PowManTool \
	RocketTool \
	SonixcamTool \
	UPSTool

GUIAPPS := \
	ps3eye

PACKAGE_TOOLS := \
	AddUSBClasses \
	AddUSBHardware \
	PsdDevLister \
	PsdErrorlog \
	$(SHELLAPPS) \
	$(GUIAPPS)

PACKAGE_ROOT_DOCS := README.md CREDITS.md LICENSE ACKNOWLEDGEMENTS
PACKAGE_DOCS := $(PACKAGE_ROOT_DOCS) $(wildcard docs/*.md)
PACKAGE_SOURCE_DOCS := $(wildcard src/docs/*)
PACKAGE_INSTALLER := support/os3/Poseidon-Install
PACKAGE_PRESETS := src/presets/Poseidon/connect.iff src/presets/Poseidon/disconnect.iff
PACKAGE_DOSDRIVERS := $(filter-out %.src,$(wildcard support/os3/Storage/DOSDrivers/*))
TRIDENT_SOURCES := Trident ActionClass CfgListClass DevWinClass IconListClass debug locale
TRIDENT_OBJECTS := $(addprefix $(OS3_TRIDENT_OBJ_DIR)/,$(addsuffix .o,$(TRIDENT_SOURCES))) $(OS3_TRIDENT_OBJ_DIR)/mui_bases.o
POSEIDON_LIBRARY_SOURCES := poseidon.library popo.gui numtostr debug
OS3_POSEIDON_OBJECTS := $(addprefix $(OS3_POSEIDON_OBJ_DIR)/,$(addsuffix .o,$(POSEIDON_LIBRARY_SOURCES)))
OS3_POSEIDON_SUPPORT_OBJECTS := \
	$(OS3_POSEIDON_OBJ_DIR)/library_startup.o \
	$(OS3_POSEIDON_OBJ_DIR)/poseidon_varargs.o \
	$(OS3_POSEIDON_OBJ_DIR)/mui_bases.o \
	$(OS3_POSEIDON_OBJ_DIR)/mui_varargs.o \
	$(OS3_POSEIDON_OBJ_DIR)/debug_stubs.o
TRIDENT_CATALOG_SOURCES := $(wildcard src/trident/catalogs/*)
TRIDENT_CATALOG_LANGS := czech italian polish russian spanish
TRIDENT_CATALOGS := $(foreach lang,$(TRIDENT_CATALOG_LANGS),$(OS3_CATALOGS_DIR)/$(lang)/System/Prefs/Trident.catalog)
OS3_CLASS_COMPAT_DEPS := \
	support/os3/compat.h \
	support/os3/class_startup.c \
	$(wildcard support/os3/include/aros/*.h) \
	$(wildcard support/os3/include/bluetooth/*.h) \
	$(wildcard support/os3/include/cybergraphx/*.h) \
	$(wildcard support/os3/include/devices/*.h) \
	$(wildcard support/os3/include/exec/*.h) \
	$(wildcard support/os3/include/hardware/cdc/*.h) \
	$(wildcard support/os3/include/irda/*.h) \
	$(wildcard support/os3/include/libraries/*.h) \
	$(wildcard support/os3/include/proto/*.h) \
	$(wildcard support/os3/include/scsi/*.h)
OS3_CLASS_OBJECTS :=
OS3_CLASS_STARTUP_OBJECTS :=
OS3_CLASS_BINARIES :=

OS3_ARCH_FLAGS := -m68020-60 -mtune=68030

OS3_COMMON_CFLAGS := \
	$(OS3_ARCH_FLAGS) \
	-noixemul \
	-fshort-enums \
	-MMD -MP \
	-Wno-int-conversion \
	-Wno-implicit-function-declaration \
	-Wno-incompatible-pointer-types \
	-D__amigaos3__ \
	-D__USE_SYSBASE \
	-DPOSEIDON_BASE_NAME=ps \
	-include $(abspath support/os3/compat.h) \
	-I$(abspath support/os3/include) \
	-I$(abspath $(SDK_DIR)/include)

OS3_LDFLAGS := -noixemul
OS3_LIBS := -lamiga
OS3_SHELLAPP_LIBS := $(OS3_LIBS) -lm
OS3_TRIDENT_CFLAGS := \
	$(OS3_COMMON_CFLAGS) \
	-Wno-discarded-qualifiers \
	-DMUIMASTER_YES_INLINE_STDARG \
	-I$(abspath $(OS3_TRIDENT_GEN_DIR)) \
	-I$(abspath src/trident)
OS3_PS3EYE_CFLAGS := \
	$(OS3_COMMON_CFLAGS) \
	-DCYBERGFX_BASE_NAME=CyberGfxBase \
	-I$(abspath src/guiapps/ps3eye)
OS3_CLASS_CFLAGS := \
	$(OS3_COMMON_CFLAGS) \
	-Wno-discarded-qualifiers \
	-DMUIMASTER_YES_INLINE_STDARG \
	-DPOSEIDON_OS3_CLASS_STARTUP
OS3_POSEIDON_CFLAGS := \
	$(OS3_COMMON_CFLAGS) \
	-Wno-discarded-qualifiers \
	-D__POSEIDON_NOLIBBASE__ \
	-DMUIMASTER_YES_INLINE_STDARG \
	-DPOSEIDON_OS3_CLASS_STARTUP \
	-DPOSEIDON_OS3_LIBRARY_GLOBAL_BASE \
	-DPOSEIDON_OS3_BUILD_LIBRARY \
	-I$(abspath $(OS3_POSEIDON_GEN_DIR)) \
	-I$(abspath src/poseidon) \
	-I$(abspath src/poseidon/include)
OS3_CLASS_LIBS := -lmui $(OS3_LIBS) -lm
OS3_TRIDENT_LIBS := -lmui $(OS3_LIBS) -lm
OS3_PS3EYE_LIBS := -lmui $(OS3_LIBS) -lm
OS3_POSEIDON_LIBS := -lmui $(OS3_LIBS) -lm
OS3_CLASS_CFLAGS_felsunxi := \
	-DGetAttrsA=FELSunxi_GetAttrsA \
	-DSetAttrsA=FELSunxi_SetAttrsA \
	-DDoMethodA=FELSunxi_DoMethodA

define OS3_CLASS_MODULE
OS3_CLASS_OBJECTS += $$(addprefix $$(OS3_CLASS_OBJ_DIR)/$(1)/,$$(addsuffix .o,$(3)))
OS3_CLASS_STARTUP_OBJECTS += $$(OS3_CLASS_OBJ_DIR)/$(1)/class_startup.o
OS3_CLASS_BINARIES += $$(OS3_CLASSES_DIR)/$(2).class

$$(OS3_CLASS_GEN_DIR)/$(1)/$(2)_libdefs.h: src/classes/$(1)/$(2).conf tools/conf_to_libdefs.py
	mkdir -p $$(dir $$@)
	$$(PYTHON) tools/conf_to_libdefs.py $(2) class $$< $$@

$$(OS3_CLASS_OBJ_DIR)/$(1)/%.o: src/classes/$(1)/%.c $$(SDK_STAMPS) $$(OS3_CLASS_GEN_DIR)/$(1)/$(2)_libdefs.h $$(OS3_CLASS_COMPAT_DEPS)
	mkdir -p $$(dir $$@)
	$$(CC) $$(OS3_CLASS_CFLAGS) $$(OS3_CLASS_CFLAGS_$(1)) -DLC_LIBDEFS_FILE=\"$$(abspath $$(OS3_CLASS_GEN_DIR)/$(1)/$(2)_libdefs.h)\" -I$$(abspath src/classes/$(1)) -c $$< -o $$@

$$(OS3_CLASS_OBJ_DIR)/$(1)/class_startup.o: support/os3/class_startup.c $$(OS3_CLASS_GEN_DIR)/$(1)/$(2)_libdefs.h $$(OS3_CLASS_COMPAT_DEPS)
	mkdir -p $$(dir $$@)
	$$(CC) $$(OS3_CLASS_CFLAGS) $$(OS3_CLASS_CFLAGS_$(1)) -DLC_LIBDEFS_FILE=\"$$(abspath $$(OS3_CLASS_GEN_DIR)/$(1)/$(2)_libdefs.h)\" -I$$(abspath src/classes/$(1)) -c $$< -o $$@

$$(OS3_CLASSES_DIR)/$(2).class: $$(addprefix $$(OS3_CLASS_OBJ_DIR)/$(1)/,$$(addsuffix .o,$(3))) $$(OS3_CLASS_OBJ_DIR)/$(1)/class_startup.o $$(OS3_CLASS_SUPPORT_OBJECTS)
	mkdir -p $$(dir $$@)
	$$(CC) $$(OS3_ARCH_FLAGS) -nostartfiles $$(OS3_LDFLAGS) -o $$@.unstripped $$^ $$(OS3_CLASS_LIBS)
	$$(STRIP) --strip-all -o $$@ $$@.unstripped
endef

$(eval $(call OS3_CLASS_MODULE,asixeth,asixeth,asixeth.class dev debug))
$(eval $(call OS3_CLASS_MODULE,arosx,arosx,arosx.class arosx.class.config.gui arosx.library debug))
$(eval $(call OS3_CLASS_MODULE,audio,usbaudio,usbaudio.class numtostr debug))
$(eval $(call OS3_CLASS_MODULE,bluetooth,bluetooth,bluetooth.class dev debug))
$(eval $(call OS3_CLASS_MODULE,bootkeyboard,bootkeyboard,bootkeyboard.class debug))
$(eval $(call OS3_CLASS_MODULE,bootmouse,bootmouse,bootmouse.class debug))
$(eval $(call OS3_CLASS_MODULE,camdmidi,camdusbmidi,camdusbmidi.class debug))
$(eval $(call OS3_CLASS_MODULE,cdcacm,cdcacm,cdcacm.class dev debug))
$(eval $(call OS3_CLASS_MODULE,cdceth,cdceth,cdceth.class cdceth_encap dev debug))
$(eval $(call OS3_CLASS_MODULE,davicometh,dm9601eth,dm9601eth.class dev debug))
$(eval $(call OS3_CLASS_MODULE,dfu,dfu,dfu.class debug))
$(eval $(call OS3_CLASS_MODULE,egalaxtouch,egalaxtouch,egalaxtouch.class debug))
$(eval $(call OS3_CLASS_MODULE,ethwrap,ethwrap,ethwrap.class dev debug))
$(eval $(call OS3_CLASS_MODULE,felsunxi,felsunxi,class_Library class_DoMethodA class_GetAttrsA class_SetAttrsA class_DeviceBinding class_FELSunxiTask))
$(eval $(call OS3_CLASS_MODULE,hid,hid,hid.class hid.gui hidctrl.gui numtostr debug))
$(eval $(call OS3_CLASS_MODULE,hub,hub,hub.class debug))
$(eval $(call OS3_CLASS_MODULE,hubss,hubss,hubss_class))
$(eval $(call OS3_CLASS_MODULE,massstorage,massstorage,massstorage.class massstorage_bulk massstorage_cbi massstorage_uas dev debug))
$(eval $(call OS3_CLASS_MODULE,moschipeth,moschipeth,moschipeth.class dev debug))
$(eval $(call OS3_CLASS_MODULE,palmpda,palmpda,palmpda.class dev debug))
$(eval $(call OS3_CLASS_MODULE,pegasuseth,pegasus,pegasus.class dev debug))
$(eval $(call OS3_CLASS_MODULE,printer,printer,printer.class dev debug))
$(eval $(call OS3_CLASS_MODULE,ptp,ptp,ptp.class numtostr debug))
$(eval $(call OS3_CLASS_MODULE,rawwrap,rawwrap,rawwrap.class dev debug))
$(eval $(call OS3_CLASS_MODULE,rndis,rndis,rndis.class dev debug if_urndis))
$(eval $(call OS3_CLASS_MODULE,serialcp210x,serialcp210x,serialcp210x.class dev debug))
$(eval $(call OS3_CLASS_MODULE,serialpl2303,serialpl2303,serialpl2303.class dev debug))
$(eval $(call OS3_CLASS_MODULE,simplemidi,simplemidi,simplemidi.class debug))
$(eval $(call OS3_CLASS_MODULE,stir4200,stir4200,stir4200.class dev debug))

ALL_OBJ_DIRS := \
	$(sort $(dir $(OS3_POSEIDON_OBJECTS) $(OS3_POSEIDON_SUPPORT_OBJECTS) \
	$(TRIDENT_OBJECTS) $(OS3_PS3EYE_OBJECTS) $(OS3_CLASS_SUPPORT_OBJECTS) \
	$(OS3_CLASS_OBJECTS) $(OS3_CLASS_STARTUP_OBJECTS)))
ALL_DEPS := $(wildcard $(foreach d,$(ALL_OBJ_DIRS),$(d)*.d))
-include $(ALL_DEPS)

.PHONY: all os3 os3-check os3-release-compare sdk shellcommands shellapps guiapps poseidon-library trident catalogs icons classobjects classes package os3-package clean distclean help

all: os3

os3: sdk shellcommands shellapps guiapps poseidon-library trident catalogs icons classes $(OS3_PACKAGE_STAMP) $(OS3_PACKAGE_ARCHIVE)

os3-check: os3
	$(PYTHON) tools/os3_check.py --build-dir $(OS3_DIR) --nm $(NM) --lha $(LHA)

os3-release-compare: os3
	@if [ -z "$(OLD_POSEIDON_RELEASE)" ]; then \
		echo "Set OLD_POSEIDON_RELEASE=/path/to/PoseidonV4 before running os3-release-compare." >&2; \
		exit 2; \
	fi
	$(PYTHON) tools/release_inventory.py compare --old "$(OLD_POSEIDON_RELEASE)" --new "$(OS3_PACKAGE_ROOT)" --lha $(LHA)

sdk: $(SDK_STAMPS)

shellcommands: $(addprefix $(OS3_C_DIR)/,$(SHELLCOMMANDS))

shellapps: $(addprefix $(OS3_C_DIR)/,$(SHELLAPPS))

guiapps: $(addprefix $(OS3_C_DIR)/,$(GUIAPPS))

poseidon-library: $(OS3_POSEIDON_LIBRARY)

trident: $(OS3_TRIDENT)

catalogs: $(TRIDENT_CATALOGS)

icons: $(OS3_TRIDENT_ICON) $(OS3_DEFAULT_PSD_ICON) $(OS3_INSTALL_ENGLISH_ICON) $(OS3_INSTALLDATA_ICON) $(OS3_PSD_ROMTAG_ICON) $(OS3_UMSD_ICON) $(OS3_UPAR_ICON)

classobjects: $(OS3_CLASS_OBJECTS)

classes: $(OS3_CLASS_BINARIES)

help:
	@echo "Targets:"
	@echo "  all (default)         Build the OS3 package"
	@echo "  os3                   Build all OS3 binaries and package"
	@echo "  os3-check             Build and run package sanity checks"
	@echo "  os3-release-compare   Compare against old V4.4 release"
	@echo "  sdk                   Generate Poseidon and usbclass SDK"
	@echo "  shellcommands         Build OS3 shell commands"
	@echo "  shellapps             Build OS3 shell applications"
	@echo "  guiapps               Build OS3 GUI applications"
	@echo "  poseidon-library      Build poseidon.library"
	@echo "  trident               Build Trident preferences GUI"
	@echo "  catalogs              Build Trident locale catalogs"
	@echo "  icons                 Generate Workbench icons"
	@echo "  classes               Build all USB class binaries"
	@echo "  classobjects          Build USB class object files only"
	@echo "  package               Build the package tree and LHA"
	@echo "  clean                 Remove OS3 build artifacts (keep SDK)"
	@echo "  distclean             Remove all build output"
	@echo "  help                  Show this help"

$(OS3_CLASS_SUPPORT_OBJ_DIR)/mui_bases.o: support/os3/mui_bases.c support/os3/compat.h
	mkdir -p $(OS3_CLASS_SUPPORT_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_CLASS_SUPPORT_OBJ_DIR)/mui_varargs.o: support/os3/mui_varargs.c support/os3/compat.h support/os3/include/libraries/mui.h
	mkdir -p $(OS3_CLASS_SUPPORT_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_CLASS_SUPPORT_OBJ_DIR)/debug_stubs.o: support/os3/debug_stubs.c support/os3/compat.h
	mkdir -p $(OS3_CLASS_SUPPORT_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_POSEIDON_LIBDEFS): src/poseidon/poseidon.conf src/poseidon/poseidon.library.c tools/conf_to_libdefs.py
	mkdir -p $(dir $@)
	$(PYTHON) tools/conf_to_libdefs.py poseidon library src/poseidon/poseidon.conf $@

$(addprefix $(OS3_POSEIDON_OBJ_DIR)/,$(addsuffix .o,$(POSEIDON_LIBRARY_SOURCES))): $(OS3_POSEIDON_OBJ_DIR)/%.o: src/poseidon/%.c $(SDK_STAMPS) $(OS3_POSEIDON_LIBDEFS) $(OS3_CLASS_COMPAT_DEPS)
	mkdir -p $(OS3_POSEIDON_OBJ_DIR)
	$(CC) $(OS3_POSEIDON_CFLAGS) -DLC_LIBDEFS_FILE=\"$(abspath $(OS3_POSEIDON_LIBDEFS))\" -c $< -o $@

$(OS3_POSEIDON_OBJ_DIR)/library_startup.o: support/os3/class_startup.c $(OS3_POSEIDON_LIBDEFS) $(OS3_CLASS_COMPAT_DEPS)
	mkdir -p $(OS3_POSEIDON_OBJ_DIR)
	$(CC) $(OS3_POSEIDON_CFLAGS) -DLC_LIBDEFS_FILE=\"$(abspath $(OS3_POSEIDON_LIBDEFS))\" -c $< -o $@

$(OS3_POSEIDON_OBJ_DIR)/poseidon_varargs.o: support/os3/poseidon_varargs.c $(SDK_STAMPS) $(OS3_POSEIDON_LIBDEFS) $(OS3_CLASS_COMPAT_DEPS)
	mkdir -p $(OS3_POSEIDON_OBJ_DIR)
	$(CC) $(OS3_POSEIDON_CFLAGS) -DLC_LIBDEFS_FILE=\"$(abspath $(OS3_POSEIDON_LIBDEFS))\" -c $< -o $@

$(OS3_POSEIDON_OBJ_DIR)/mui_bases.o: support/os3/mui_bases.c support/os3/compat.h
	mkdir -p $(OS3_POSEIDON_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_POSEIDON_OBJ_DIR)/mui_varargs.o: support/os3/mui_varargs.c support/os3/compat.h support/os3/include/libraries/mui.h
	mkdir -p $(OS3_POSEIDON_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_POSEIDON_OBJ_DIR)/debug_stubs.o: support/os3/debug_stubs.c support/os3/compat.h
	mkdir -p $(OS3_POSEIDON_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_POSEIDON_LIBRARY): $(OS3_POSEIDON_OBJECTS) $(OS3_POSEIDON_SUPPORT_OBJECTS)
	mkdir -p $(OS3_LIBS_DIR)
	$(CC) $(OS3_ARCH_FLAGS) -nostartfiles $(OS3_LDFLAGS) -o $@.unstripped $^ $(OS3_POSEIDON_LIBS)
	$(STRIP) --strip-all -o $@ $@.unstripped

package os3-package: $(OS3_PACKAGE_STAMP) $(OS3_PACKAGE_ARCHIVE)

$(SDK_HEADER_STAMP):
	mkdir -p $(SDK_DIR)
	rm -rf $(SDK_DIR)/include
	mkdir -p $(SDK_DIR)/include
	cp -R include/. $(SDK_DIR)/include/
	find $(SDK_DIR)/include -type f -name .DS_Store -delete
	rm -f $(SDK_DIR)/.headers.*.stamp
	touch $@

$(SDK_DIR)/lib/sfd/poseidon.sfd: src/poseidon/poseidon.conf tools/conf_to_sfd.py
	mkdir -p $(dir $@)
	$(PYTHON) tools/conf_to_sfd.py poseidon $< $@

$(SDK_DIR)/lib/sfd/usbclass.sfd: src/classes/usbclass.conf tools/conf_to_sfd.py
	mkdir -p $(dir $@)
	$(PYTHON) tools/conf_to_sfd.py usbclass $< $@

$(SDK_DIR)/.poseidon-sdk.stamp: $(SDK_HEADER_STAMP) $(SDK_DIR)/lib/sfd/poseidon.sfd
	mkdir -p $(SDK_DIR)/include/clib $(SDK_DIR)/include/proto $(SDK_DIR)/include/inline $(SDK_DIR)/include/pragmas $(SDK_DIR)/include/lvo $(SDK_DIR)/lib/fd
	$(SFDC) --target=m68k-amigaos --mode=clib --output=$(SDK_DIR)/include/clib/poseidon_protos.h $(SDK_DIR)/lib/sfd/poseidon.sfd
	$(SFDC) --target=m68k-amigaos --mode=proto --output=$(SDK_DIR)/include/proto/poseidon.h $(SDK_DIR)/lib/sfd/poseidon.sfd
	$(SFDC) --target=m68k-amigaos --mode=macros --output=$(SDK_DIR)/include/inline/poseidon.h $(SDK_DIR)/lib/sfd/poseidon.sfd
	$(SFDC) --target=m68k-amigaos --mode=pragmas --output=$(SDK_DIR)/include/pragmas/poseidon_pragmas.h $(SDK_DIR)/lib/sfd/poseidon.sfd
	$(SFDC) --target=m68k-amigaos --mode=lvo --output=$(SDK_DIR)/include/lvo/poseidon.i $(SDK_DIR)/lib/sfd/poseidon.sfd
	$(SFDC) --target=m68k-amigaos --mode=fd --output=$(SDK_DIR)/lib/fd/poseidon_lib.fd $(SDK_DIR)/lib/sfd/poseidon.sfd
	touch $@

$(SDK_DIR)/.usbclass-sdk.stamp: $(SDK_HEADER_STAMP) $(SDK_DIR)/lib/sfd/usbclass.sfd
	mkdir -p $(SDK_DIR)/include/clib $(SDK_DIR)/include/proto $(SDK_DIR)/include/inline $(SDK_DIR)/include/pragmas $(SDK_DIR)/include/lvo $(SDK_DIR)/lib/fd
	$(SFDC) --target=m68k-amigaos --mode=clib --output=$(SDK_DIR)/include/clib/usbclass_protos.h $(SDK_DIR)/lib/sfd/usbclass.sfd
	$(SFDC) --target=m68k-amigaos --mode=proto --output=$(SDK_DIR)/include/proto/usbclass.h $(SDK_DIR)/lib/sfd/usbclass.sfd
	$(SFDC) --target=m68k-amigaos --mode=macros --output=$(SDK_DIR)/include/inline/usbclass.h $(SDK_DIR)/lib/sfd/usbclass.sfd
	$(SFDC) --target=m68k-amigaos --mode=pragmas --output=$(SDK_DIR)/include/pragmas/usbclass_pragmas.h $(SDK_DIR)/lib/sfd/usbclass.sfd
	$(SFDC) --target=m68k-amigaos --mode=lvo --output=$(SDK_DIR)/include/lvo/usbclass.i $(SDK_DIR)/lib/sfd/usbclass.sfd
	$(SFDC) --target=m68k-amigaos --mode=fd --output=$(SDK_DIR)/lib/fd/usbclass_lib.fd $(SDK_DIR)/lib/sfd/usbclass.sfd
	touch $@

$(addprefix $(OS3_C_DIR)/,$(SHELLCOMMANDS)): $(OS3_C_DIR)/%: src/poseidon/shellcommands/%.c $(SDK_STAMPS) support/os3/compat.h
	mkdir -p $(OS3_C_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -o $@.unstripped $< $(OS3_LDFLAGS) $(OS3_LIBS)
	$(STRIP) --strip-all -o $@ $@.unstripped

$(addprefix $(OS3_C_DIR)/,$(SHELLAPPS)): $(OS3_C_DIR)/%: src/shellapps/%.c $(SDK_STAMPS) support/os3/compat.h support/os3/include/proto/debug.h
	mkdir -p $(OS3_C_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -I$(abspath src/shellapps) -o $@.unstripped $< $(OS3_LDFLAGS) $(OS3_SHELLAPP_LIBS)
	$(STRIP) --strip-all -o $@ $@.unstripped

$(OS3_PS3EYE_OBJ_DIR)/%.o: src/guiapps/ps3eye/%.c $(SDK_STAMPS) support/os3/compat.h support/os3/include/aros/debug.h support/os3/include/cybergraphx/cybergraphics.h
	mkdir -p $(OS3_PS3EYE_OBJ_DIR)
	$(CC) $(OS3_PS3EYE_CFLAGS) -c $< -o $@

$(OS3_PS3EYE_OBJ_DIR)/mui_bases.o: support/os3/mui_bases.c support/os3/compat.h
	mkdir -p $(OS3_PS3EYE_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_C_DIR)/ps3eye: $(OS3_PS3EYE_OBJECTS)
	mkdir -p $(OS3_C_DIR)
	$(CC) $(OS3_ARCH_FLAGS) $(OS3_LDFLAGS) -o $@.unstripped $(OS3_PS3EYE_OBJECTS) $(OS3_PS3EYE_LIBS)
	$(STRIP) --strip-all -o $@ $@.unstripped

$(OS3_TRIDENT_STRINGS): src/trident/catalogs/trident.cd support/flexcat/C_h_aros.sd
	mkdir -p $(dir $@)
	$(FLEXCAT) $< $@=support/flexcat/C_h_aros.sd QUIET

$(addprefix $(OS3_TRIDENT_OBJ_DIR)/,$(addsuffix .o,$(TRIDENT_SOURCES))): $(OS3_TRIDENT_OBJ_DIR)/%.o: src/trident/%.c $(SDK_STAMPS) $(OS3_TRIDENT_STRINGS) $(TRIDENT_CATALOG_SOURCES) support/os3/compat.h support/os3/include/aros/symbolsets.h support/os3/include/proto/debug.h
	mkdir -p $(OS3_TRIDENT_OBJ_DIR)
	$(CC) $(OS3_TRIDENT_CFLAGS) -c $< -o $@

$(OS3_TRIDENT_OBJ_DIR)/mui_bases.o: support/os3/mui_bases.c support/os3/compat.h
	mkdir -p $(OS3_TRIDENT_OBJ_DIR)
	$(CC) $(OS3_COMMON_CFLAGS) -c $< -o $@

$(OS3_TRIDENT): $(TRIDENT_OBJECTS)
	mkdir -p $(OS3_PREFS_DIR)
	$(CC) $(OS3_ARCH_FLAGS) $(OS3_LDFLAGS) -o $@.unstripped $(TRIDENT_OBJECTS) $(OS3_TRIDENT_LIBS)
	$(STRIP) --strip-all -o $@ $@.unstripped

$(OS3_CATALOGS_DIR)/%/System/Prefs/Trident.catalog: src/trident/catalogs/trident.cd src/trident/catalogs/%.ct
	mkdir -p $(dir $@)
	$(FLEXCAT) $< $(word 2,$^) CATALOG=$@ QUIET

$(OS3_DEFAULT_PSD_ICON): src/trident/icons/def_PSD.info.src src/trident/icons/def_PSD.png
	mkdir -p $(dir $@)
	$(ILBMTOICON) $< $(word 2,$^) $@

$(OS3_TRIDENT_ICON): support/icons/trident/Trident.info.src support/icons/trident/Trident.png
	mkdir -p $(dir $@)
	$(ILBMTOICON) $< $(word 2,$^) $@

$(OS3_INSTALL_ENGLISH_ICON): support/os3/icons/Install_English.info.src src/trident/icons/def_PSD.png
	mkdir -p $(dir $@)
	$(ILBMTOICON) $< $(word 2,$^) $@

$(OS3_INSTALLDATA_ICON): support/os3/icons/InstallData.info.src src/trident/icons/def_PSD.png
	mkdir -p $(dir $@)
	$(ILBMTOICON) $< $(word 2,$^) $@

$(OS3_PSD_ROMTAG_ICON): support/os3/PsdRomTag.info.src src/trident/icons/def_PSD.png
	mkdir -p $(dir $@)
	$(ILBMTOICON) $< $(word 2,$^) $@

$(OS3_UMSD_ICON): support/os3/Storage/DOSDrivers/UMSD.info.src src/trident/MasonIcons/Class_MassStorage
	mkdir -p $(dir $@)
	$(ILBMTOICON) $< $(word 2,$^) $@

$(OS3_UPAR_ICON): support/os3/Storage/DOSDrivers/UPAR.info.src src/trident/MasonIcons/Class_Printer
	mkdir -p $(dir $@)
	$(ILBMTOICON) $< $(word 2,$^) $@

$(OS3_PACKAGE_STAMP): Makefile $(addprefix $(OS3_C_DIR)/,$(PACKAGE_TOOLS)) $(OS3_C_DIR)/PsdStackLoader $(OS3_POSEIDON_LIBRARY) $(OS3_TRIDENT) $(TRIDENT_CATALOGS) $(OS3_TRIDENT_ICON) $(OS3_DEFAULT_PSD_ICON) $(OS3_INSTALL_ENGLISH_ICON) $(OS3_INSTALLDATA_ICON) $(OS3_PSD_ROMTAG_ICON) $(OS3_UMSD_ICON) $(OS3_UPAR_ICON) $(OS3_CLASS_BINARIES) $(PACKAGE_PRESETS) $(PACKAGE_DOCS) $(PACKAGE_SOURCE_DOCS) $(PACKAGE_DOSDRIVERS) $(PACKAGE_INSTALLER) support/os3/PsdRomTag
	rm -rf $(OS3_PACKAGE_ROOT)
	mkdir -p $(OS3_INSTALLDATA_DIR)/Tools
	mkdir -p $(OS3_INSTALLDATA_DIR)/Libs
	mkdir -p $(OS3_INSTALLDATA_DIR)/Classes/USB
	mkdir -p $(OS3_INSTALLDATA_DIR)/Storage/DOSDrivers
	mkdir -p $(OS3_INSTALLDATA_DIR)/Prefs/Presets/Poseidon
	mkdir -p $(OS3_INSTALLDATA_DIR)/Prefs/Env-Archive/SYS
	mkdir -p $(OS3_INSTALLDATA_DIR)/Locale/Catalogs
	mkdir -p $(OS3_INSTALLDATA_DIR)/Docs
	mkdir -p $(OS3_INSTALLDATA_DIR)/Docs/SourceDocs
	set -e; for tool in $(PACKAGE_TOOLS); do cp $(OS3_C_DIR)/$$tool $(OS3_INSTALLDATA_DIR)/Tools/; done
	set -e; for class in $(OS3_CLASS_BINARIES); do cp $$class $(OS3_INSTALLDATA_DIR)/Classes/USB/; done
	cp $(OS3_POSEIDON_LIBRARY) $(OS3_INSTALLDATA_DIR)/Libs/poseidon.library
	cp $(OS3_C_DIR)/PsdStackLoader $(OS3_INSTALLDATA_DIR)/PsdStackloader
	cp support/os3/PsdRomTag $(OS3_INSTALLDATA_DIR)/PsdRomTag
	cp $(OS3_PSD_ROMTAG_ICON) $(OS3_INSTALLDATA_DIR)/PsdRomTag.info
	cp $(OS3_TRIDENT) $(OS3_INSTALLDATA_DIR)/Prefs/Trident
	cp $(OS3_TRIDENT_ICON) $(OS3_INSTALLDATA_DIR)/Prefs/Trident.info
	cp $(OS3_DEFAULT_PSD_ICON) $(OS3_INSTALLDATA_DIR)/Prefs/Env-Archive/SYS/def_PSD.info
	cp src/presets/Poseidon/connect.iff $(OS3_INSTALLDATA_DIR)/Prefs/Presets/Poseidon/Connect.iff
	cp src/presets/Poseidon/disconnect.iff $(OS3_INSTALLDATA_DIR)/Prefs/Presets/Poseidon/Disconnect.iff
	cp $(PACKAGE_DOSDRIVERS) $(OS3_INSTALLDATA_DIR)/Storage/DOSDrivers/
	cp $(OS3_UMSD_ICON) $(OS3_INSTALLDATA_DIR)/Storage/DOSDrivers/UMSD.info
	cp $(OS3_UPAR_ICON) $(OS3_INSTALLDATA_DIR)/Storage/DOSDrivers/UPAR.info
	set -e; for lang in $(TRIDENT_CATALOG_LANGS); do mkdir -p $(OS3_INSTALLDATA_DIR)/Locale/Catalogs/$$lang/System/Prefs; cp $(OS3_CATALOGS_DIR)/$$lang/System/Prefs/Trident.catalog $(OS3_INSTALLDATA_DIR)/Locale/Catalogs/$$lang/System/Prefs/; done
	cp $(PACKAGE_ROOT_DOCS) $(OS3_PACKAGE_ROOT)/
	cp $(PACKAGE_INSTALLER) $(OS3_PACKAGE_ROOT)/Poseidon-Install
	cp $(OS3_INSTALL_ENGLISH_ICON) $(OS3_PACKAGE_ROOT)/Install_English.info
	cp $(OS3_INSTALLDATA_ICON) $(OS3_PACKAGE_ROOT)/InstallData.info
	cp docs/*.md $(OS3_INSTALLDATA_DIR)/Docs/
	cp src/docs/* $(OS3_INSTALLDATA_DIR)/Docs/SourceDocs/
	cd $(OS3_PACKAGE_ROOT) && find . -type f ! -name MANIFEST.txt | sed 's#^\./##' | LC_ALL=C sort > MANIFEST.txt
	mkdir -p $(dir $@)
	touch $@

$(OS3_PACKAGE_ARCHIVE): $(OS3_PACKAGE_STAMP)
	rm -f $@
	cd $(OS3_DIR)/package && $(LHA) aq $(abspath $@) Poseidon

clean:
	rm -rf $(OS3_DIR)

distclean:
	rm -rf $(BUILD_DIR)
