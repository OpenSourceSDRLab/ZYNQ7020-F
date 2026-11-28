FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

SRC_URI:append = " file://bsp.cfg"
KERNEL_FEATURES:append = " bsp.cfg"
SRC_URI += "file://user_2025-06-29-05-24-00.cfg \
            file://user_2025-06-29-05-39-00.cfg \
            file://user_2025-06-29-05-44-00.cfg \
            "

