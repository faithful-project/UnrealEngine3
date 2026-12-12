include("${CMAKE_CURRENT_LIST_DIR}/Win32ImportLibrary.cmake")

function(ue3_find_retail_physx)
    set(physx "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../Development/External/PhysX")
    if(NOT EXISTS "${physx}/FC7-ORIGIN.json")
        message(FATAL_ERROR "Initialize the engine's pinned FC7 PhysX SDK with git submodule update --init --recursive")
    endif()
    set(sdk "${physx}/SDKs")
    set(loader "${sdk}/lib/Win32/PhysXLoader.lib")
    set(extensions_include "${sdk}/PhysXExtensions/include")
    set(nxd_include "${physx}/Nxd/include")
    set(nxd_library "${physx}/Nxd/lib/win32/libnxdoublebuffered_release.lib")
    set(missing)
    foreach(path IN ITEMS
            "${sdk}/Foundation/include/NxVersionNumber.h"
            "${sdk}/Foundation/include/NxFoundation.h"
            "${sdk}/Physics/include/NxPhysics.h"
            "${sdk}/Cooking/include/NxCooking.h"
            "${sdk}/PhysXLoader/include/PhysXLoader.h"
            "${loader}"
            "${extensions_include}/NxExtensions.h"
            "${extensions_include}/NxExtensionQuickLoad.h"
            "${nxd_include}/NxdScene.h"
            "${nxd_library}")
        if(NOT EXISTS "${path}" OR IS_DIRECTORY "${path}")
            list(APPEND missing "${path}")
        endif()
    endforeach()

    if(missing)
        list(JOIN missing "\n  " missing_text)
        message(FATAL_ERROR "PhysX 2.8.0 Win32 inputs are missing:\n  ${missing_text}")
    endif()

    file(SHA256 "${loader}" loader_hash)
    if(NOT loader_hash STREQUAL "108e1cb25306d0cd514219816e1d1054aa1888e36e9fcab7fac64a54f0927183")
        message(FATAL_ERROR "Unexpected PhysXLoader.lib SHA-256: ${loader_hash}")
    endif()

    set(retail_physx_includes
        "${sdk}/Foundation/include" "${sdk}/Physics/include"
        "${sdk}/Cooking/include" "${sdk}/PhysXLoader/include"
        "${extensions_include}" "${nxd_include}" PARENT_SCOPE)
    set(retail_physx_loader "${loader}" PARENT_SCOPE)
    set(retail_physx_nxd_library "${nxd_library}" PARENT_SCOPE)
endfunction()

function(ue3_link_retail_physx target)
    ue3_add_win32_import_library(RetailPhysXExtensions
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/PhysXExtensions.def")

    target_include_directories(${target} SYSTEM PUBLIC ${retail_physx_includes})
    target_compile_definitions(${target} PUBLIC WITH_NOVODEX=1 UE3_RETAIL_EXPLICIT_PHYSX_LINK=1)
    target_link_libraries(${target} PUBLIC "${retail_physx_loader}" RetailPhysXExtensions
        "${retail_physx_nxd_library}" legacy_stdio_definitions delayimp)
    target_link_options(${target} INTERFACE /DELAYLOAD:PhysXLoader.dll)
    ue3_td_physx_runtime_files(runtime_dlls)
    set_property(TARGET ${target} APPEND PROPERTY UE3_RUNTIME_DLLS ${runtime_dlls})
endfunction()

function(ue3_td_physx_runtime_files out)
    set(UE3_TD_PHYSX_REDISTRIBUTABLE
        "${UE3_DEPENDENCIES_DIR}/PhysX-2.8.0-FC7/bin" CACHE PATH
        "Directory containing the licensed PhysX 2.8.0 FC7 Win32 redistributable")
    set(files)
    foreach(name IN ITEMS PhysXLoader PhysXExtensions PhysXCore PhysXDevice NxCooking NxCharacter)
        set(path "${UE3_TD_PHYSX_REDISTRIBUTABLE}/${name}.dll")
        if(NOT EXISTS "${path}" OR IS_DIRECTORY "${path}")
            message(FATAL_ERROR "Missing PhysX 2.8.0 FC7 redistributable: ${path}. Set UE3_TD_PHYSX_REDISTRIBUTABLE to the authorized Win32 redistributable directory.")
        endif()
        list(APPEND files "${path}")
    endforeach()
    set(${out} "${files}" PARENT_SCOPE)
endfunction()
