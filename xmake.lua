add_rules("mode.debug", "mode.release")

target("cpp_mavlink_parser")
    set_kind("binary")
    set_languages("cxx20")
    add_files("src/*.cpp")
    add_includedirs(
        "third_party/mavlink/c_library_v2",
        "third_party/mavlink/c_library_v2/ardupilotmega"
    )
    if is_plat("windows", "mingw") then
        add_syslinks("ws2_32")
    end
