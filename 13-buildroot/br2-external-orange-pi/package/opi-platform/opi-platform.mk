OPI_PLATFORM_VERSION = 1.0
OPI_PLATFORM_SITE = $(BR2_EXTERNAL_OPI_LAB_PATH)/package/opi-platform/src
OPI_PLATFORM_SITE_METHOD = local
OPI_PLATFORM_DEPENDENCIES = host-dtc

$(eval $(kernel-module))
$(eval $(generic-package))
