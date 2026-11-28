FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

SRC_URI:append = " file://bsp.cfg"
KERNEL_FEATURES:append = " bsp.cfg"
SRC_URI += "file://user_2025-06-30-14-05-00.cfg \
            file://user_2025-07-08-14-16-00.cfg \
            file://user_2025-07-11-14-02-00.cfg \
            "

