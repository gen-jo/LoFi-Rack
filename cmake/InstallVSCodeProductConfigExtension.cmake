function(ba_install_vscode_product_config_extension extension_dir build_dir)
  if(NOT EXISTS "${extension_dir}/package.json")
    message(STATUS "VS Code product-config extension not found at ${extension_dir}. Skipping auto-install.")
    return()
  endif()

  if(DEFINED ENV{BA_DISABLE_VSCODE_EXTENSION_AUTOINSTALL} AND NOT "$ENV{BA_DISABLE_VSCODE_EXTENSION_AUTOINSTALL}" STREQUAL "")
    message(STATUS "Skipping VS Code extension auto-install because BA_DISABLE_VSCODE_EXTENSION_AUTOINSTALL is set.")
    return()
  endif()

  file(READ "${extension_dir}/package.json" BA_EXTENSION_PACKAGE_JSON)

  string(JSON BA_EXTENSION_NAME ERROR_VARIABLE BA_EXTENSION_NAME_ERROR GET "${BA_EXTENSION_PACKAGE_JSON}" name)
  string(JSON BA_EXTENSION_PUBLISHER ERROR_VARIABLE BA_EXTENSION_PUBLISHER_ERROR GET "${BA_EXTENSION_PACKAGE_JSON}" publisher)
  string(JSON BA_EXTENSION_VERSION ERROR_VARIABLE BA_EXTENSION_VERSION_ERROR GET "${BA_EXTENSION_PACKAGE_JSON}" version)

  if(BA_EXTENSION_NAME_ERROR OR BA_EXTENSION_PUBLISHER_ERROR OR BA_EXTENSION_VERSION_ERROR)
    message(WARNING "Failed to parse extension metadata from ${extension_dir}/package.json. Skipping auto-install.")
    return()
  endif()

  set(BA_EXTENSION_ID "${BA_EXTENSION_PUBLISHER}.${BA_EXTENSION_NAME}")

  find_program(BA_VSCODE_CLI NAMES code code-insiders)
  find_program(BA_NPX_CLI NAMES npx)

  if(BA_VSCODE_CLI AND BA_NPX_CLI)
    set(BA_EXTENSION_VSIX_PATH "${build_dir}/ba-product-config-editor.vsix")

    execute_process(
      COMMAND "${BA_NPX_CLI}" --yes @vscode/vsce package --allow-missing-repository --out "${BA_EXTENSION_VSIX_PATH}"
      WORKING_DIRECTORY "${extension_dir}"
      RESULT_VARIABLE BA_VSCE_RESULT
      OUTPUT_VARIABLE BA_VSCE_STDOUT
      ERROR_VARIABLE BA_VSCE_STDERR
    )

    if(BA_VSCE_RESULT EQUAL 0)
      execute_process(
        COMMAND "${BA_VSCODE_CLI}" --install-extension "${BA_EXTENSION_VSIX_PATH}" --force
        RESULT_VARIABLE BA_INSTALL_RESULT
        OUTPUT_VARIABLE BA_INSTALL_STDOUT
        ERROR_VARIABLE BA_INSTALL_STDERR
      )

      if(BA_INSTALL_RESULT EQUAL 0)
        message(STATUS "Installed/updated local VS Code product-config extension from ${BA_EXTENSION_VSIX_PATH}")
        return()
      endif()

      string(STRIP "${BA_INSTALL_STDERR}" BA_INSTALL_STDERR)
      if(BA_INSTALL_STDERR STREQUAL "")
        string(STRIP "${BA_INSTALL_STDOUT}" BA_INSTALL_STDERR)
      endif()

      message(STATUS
        "VSIX install via VS Code CLI failed for ${BA_EXTENSION_ID}. Falling back to unpacked installation. "
        "Details: ${BA_INSTALL_STDERR}"
      )
    else()
      string(STRIP "${BA_VSCE_STDERR}" BA_VSCE_STDERR)
      if(BA_VSCE_STDERR STREQUAL "")
        string(STRIP "${BA_VSCE_STDOUT}" BA_VSCE_STDERR)
      endif()

      message(STATUS
        "VSIX packaging failed for ${BA_EXTENSION_ID}. Falling back to unpacked installation. "
        "Details: ${BA_VSCE_STDERR}"
      )
    endif()
  elseif(BA_VSCODE_CLI AND NOT BA_NPX_CLI)
    message(STATUS
      "VS Code CLI was found but npx was not found. "
      "Falling back to unpacked extension installation for ${BA_EXTENSION_ID}."
    )
  else()
    message(STATUS
      "VS Code CLI was not found (expected `code` or `code-insiders`). "
      "Falling back to unpacked extension installation for ${BA_EXTENSION_ID}."
    )
  endif()

  set(BA_VSCODE_EXTENSIONS_ROOT "")

  if(WIN32)
    if(DEFINED ENV{USERPROFILE} AND NOT "$ENV{USERPROFILE}" STREQUAL "")
      set(BA_VSCODE_EXTENSIONS_ROOT "$ENV{USERPROFILE}/.vscode/extensions")
    endif()
  else()
    if(DEFINED ENV{HOME} AND NOT "$ENV{HOME}" STREQUAL "")
      set(BA_VSCODE_EXTENSIONS_ROOT "$ENV{HOME}/.vscode/extensions")
    endif()
  endif()

  if(BA_VSCODE_EXTENSIONS_ROOT STREQUAL "")
    message(WARNING
      "Unable to determine VS Code extensions directory for unpacked install. "
      "Set HOME/USERPROFILE correctly or install with VS Code CLI manually."
    )
    return()
  endif()

  set(BA_UNPACKED_DESTINATION "${BA_VSCODE_EXTENSIONS_ROOT}/${BA_EXTENSION_ID}-${BA_EXTENSION_VERSION}")

  file(MAKE_DIRECTORY "${BA_VSCODE_EXTENSIONS_ROOT}")
  file(REMOVE_RECURSE "${BA_UNPACKED_DESTINATION}")
  file(MAKE_DIRECTORY "${BA_UNPACKED_DESTINATION}")

  file(COPY "${extension_dir}/" DESTINATION "${BA_UNPACKED_DESTINATION}"
       PATTERN ".git" EXCLUDE
       PATTERN ".git/**" EXCLUDE
       PATTERN "*.vsix" EXCLUDE)

  message(STATUS
    "Installed/updated local VS Code product-config extension as unpacked files at ${BA_UNPACKED_DESTINATION}. "
    "Reload VS Code window if needed."
  )
endfunction()
