FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

SRC_URI:append = " file://bsp.cfg"
KERNEL_FEATURES:append = " bsp.cfg"
SRC_URI += "file://user_2024-09-15-07-01-00.cfg \
            file://user_2024-09-15-07-13-00.cfg \
            file://user_2024-09-15-10-40-00.cfg \
            file://user_2024-09-15-16-20-00.cfg \
            file://user_2024-12-16-14-50-00.cfg \
            file://user_2024-12-16-15-00-00.cfg \
            "

