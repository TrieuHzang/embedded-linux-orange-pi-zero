OPI_MMIO_VERSION = 1.0
OPI_MMIO_SITE = $(BR2_EXTERNAL_OPI_LAB_PATH)/package/opi-mmio/src
OPI_MMIO_SITE_METHOD = local

$(eval $(kernel-module))
$(eval $(generic-package))
