OPI_HELLO_VERSION = 1.0
OPI_HELLO_SITE = $(BR2_EXTERNAL_OPI_LAB_PATH)/package/opi-hello/src
OPI_HELLO_SITE_METHOD = local

define OPI_HELLO_BUILD_CMDS
	$(TARGET_CC) $(TARGET_CFLAGS) $(@D)/main.c -o $(@D)/opi-hello $(TARGET_LDFLAGS)
endef

define OPI_HELLO_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/opi-hello $(TARGET_DIR)/usr/bin/opi-hello
endef

$(eval $(generic-package))
