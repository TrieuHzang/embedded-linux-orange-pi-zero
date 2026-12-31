OPI_IOCTL_VERSION = 1.0
OPI_IOCTL_SITE = $(BR2_EXTERNAL_OPI_LAB_PATH)/package/opi-ioctl/src
OPI_IOCTL_SITE_METHOD = local

define OPI_IOCTL_BUILD_CMDS
	$(TARGET_CC) $(TARGET_CFLAGS) $(@D)/ioctl_app.c -o $(@D)/opi-ioctl $(TARGET_LDFLAGS)
endef

define OPI_IOCTL_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/opi-ioctl $(TARGET_DIR)/usr/bin/opi-ioctl
endef

$(eval $(kernel-module))
$(eval $(generic-package))
