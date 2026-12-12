find_program(UE3_DIRTYSDK_MSBUILD NAMES MSBuild.exe REQUIRED)
set(dirtysdk "${CMAKE_CURRENT_SOURCE_DIR}/Source")
set(dirtysdk_build "${CMAKE_CURRENT_BINARY_DIR}/work")
set(dirtysdk_project "${dirtysdk_build}/dirtysock.vcxproj")
set(dirtysdk_library "${dirtysdk_build}/Release/lib/dirtysock.lib")
string(REGEX MATCH "^[0-9.]+" dirtysdk_windows_sdk "$ENV{WindowsSDKVersion}")
file(GLOB_RECURSE dirtysdk_sources CONFIGURE_DEPENDS LIST_DIRECTORIES FALSE
    "${dirtysdk}/core/*" "${dirtysdk}/platform/*")

add_custom_command(OUTPUT "${dirtysdk_library}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${dirtysdk_build}"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory "${dirtysdk}/core" "${dirtysdk_build}/core"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory "${dirtysdk}/platform" "${dirtysdk_build}/platform"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${dirtysdk}/dirtysock.vcxproj" "${dirtysdk_project}"
    COMMAND "${UE3_DIRTYSDK_MSBUILD}" "${dirtysdk_project}" /nologo /v:minimal
        /p:Configuration=Release /p:Platform=Win32 /p:PlatformToolset=v143
        "/p:WindowsTargetPlatformVersion=${dirtysdk_windows_sdk}"
    DEPENDS "${dirtysdk}/dirtysock.vcxproj" ${dirtysdk_sources}
    VERBATIM)
add_custom_target(UE3DirtySDKBuild DEPENDS "${dirtysdk_library}")

add_library(UE3DirtySDK STATIC IMPORTED GLOBAL)
set_target_properties(UE3DirtySDK PROPERTIES
    IMPORTED_LOCATION "${dirtysdk_library}"
    INTERFACE_INCLUDE_DIRECTORIES "${dirtysdk}/core/include;${dirtysdk}/platform"
    INTERFACE_LINK_LIBRARIES "ws2_32;winmm")
add_dependencies(UE3DirtySDK UE3DirtySDKBuild)
add_library(UE3::DirtySDK ALIAS UE3DirtySDK)
