if("$ENV{HOME}" STREQUAL "")
    message(FATAL_ERROR "HOME must be set to install the fn-cswitch LaunchAgent")
endif()

set(label "local.fn-cswitch")
set(plist "$ENV{HOME}/Library/LaunchAgents/${label}.plist")
set(executable "${CMAKE_INSTALL_PREFIX}/bin/fn-cswitch")
string(REPLACE "&" "&amp;" executable "${executable}")
string(REPLACE "<" "&lt;" executable "${executable}")
string(REPLACE ">" "&gt;" executable "${executable}")

file(CONFIGURE OUTPUT "$ENV{DESTDIR}${plist}" CONTENT [=[
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "https://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>Label</key>
    <string>@label@</string>
    <key>ProgramArguments</key>
    <array>
        <string>@executable@</string>
    </array>
    <key>RunAtLoad</key>
    <true/>
</dict>
</plist>
]=] @ONLY)
list(APPEND CMAKE_INSTALL_MANIFEST_FILES "${plist}")

if(NOT "$ENV{DESTDIR}" STREQUAL "")
    return()
endif()

execute_process(COMMAND /usr/bin/id -u OUTPUT_VARIABLE uid
                OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
set(domain "gui/${uid}")
execute_process(COMMAND /bin/launchctl print "${domain}"
                RESULT_VARIABLE result OUTPUT_QUIET ERROR_QUIET)
if(NOT result STREQUAL "0")
    message(STATUS "The fn-cswitch LaunchAgent will start at the next login")
    return()
endif()

execute_process(COMMAND /bin/launchctl print "${domain}/${label}"
                RESULT_VARIABLE result OUTPUT_QUIET ERROR_QUIET)
if(result STREQUAL "0")
    execute_process(COMMAND /bin/launchctl bootout "${domain}/${label}"
                    COMMAND_ERROR_IS_FATAL ANY)
endif()

execute_process(COMMAND /bin/launchctl bootstrap "${domain}" "${plist}"
                COMMAND_ERROR_IS_FATAL ANY)
