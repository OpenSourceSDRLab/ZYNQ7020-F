FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append = " file://platform-top.h file://bsp.cfg"
SRC_URI += "file://user_2024-09-15-06-44-00.cfg \
            file://user_2024-09-15-15-00-00.cfg \
            file://user_2024-12-16-14-28-00.cfg \
            file://user_2024-12-23-06-08-00.cfg \
            "

