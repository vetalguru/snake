# What "cpack -G DEB" and tools/build-msi.sh put into the installers.
set(CPACK_PACKAGE_NAME snake)
set(CPACK_PACKAGE_VENDOR vetalguru)
set(CPACK_PACKAGE_CONTACT "vetalguru <vetalguru@users.noreply.github.com>")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Classic Snake game")
set(CPACK_PACKAGE_DESCRIPTION
    "Turn the snake with the arrow keys and eat the apples: each one makes the
snake one segment longer. Fill the whole field to win.")
set(CPACK_PACKAGE_HOMEPAGE_URL https://github.com/vetalguru/snake)
set(CPACK_STRIP_FILES ON)
# The rights of the directories must not depend on the umask of the build.
set(CPACK_INSTALL_DEFAULT_DIRECTORY_PERMISSIONS
    OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

if(WIN32)
    set(CPACK_PACKAGE_NAME Snake)
    set(CPACK_PACKAGE_FILE_NAME "Snake-${PROJECT_VERSION}-x86_64")
    set(CPACK_PACKAGE_INSTALL_DIRECTORY Snake)
    set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_BINARY_DIR}/LICENSE.txt")
    # Windows finds the old version by this number and replaces it, so it must never change.
    set(CPACK_WIX_UPGRADE_GUID 0E34BB1D-C774-42D9-B9C3-1722DF2F9852)
    set(CPACK_WIX_PRODUCT_ICON "${PROJECT_SOURCE_DIR}/res/snake.ico")
    set(CPACK_WIX_PROPERTY_ARPURLINFOABOUT ${CPACK_PACKAGE_HOMEPAGE_URL})
    # Without this the shortcut is only for the user who runs the installer (CMP0172).
    set(CPACK_WIX_INSTALL_SCOPE perMachine)
    # A shortcut right in the start menu, not in a folder of its own.
    set(CPACK_PACKAGE_EXECUTABLES Snake Snake)
    set(CPACK_WIX_PROGRAM_MENU_FOLDER ".")
else()
    set(CPACK_PACKAGING_INSTALL_PREFIX /usr)
    set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
    set(CPACK_DEBIAN_PACKAGE_SECTION games)
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
    if(QT_VERSION_MAJOR EQUAL 6)
        # Qt loads the plugin that opens windows at run time, so dpkg-shlibdeps does not see it.
        set(CPACK_DEBIAN_PACKAGE_DEPENDS qt6-qpa-plugins)
    endif()
endif()
include(CPack)
