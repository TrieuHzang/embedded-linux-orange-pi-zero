OPI_LED_VERSION = 1.0
OPI_LED_SITE = $(BR2_EXTERNAL_OPI_LAB_PATH)/package/opi-led/src
OPI_LED_SITE_METHOD = local

$(eval $(kernel-module))
$(eval $(generic-package))
