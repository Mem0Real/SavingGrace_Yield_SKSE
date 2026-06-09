set_xmakever("2.8.2")

includes("lib/commonlibsse-ng")

set_project("SavingGrace_Yield_SKSE")
set_version("1.0.0")
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")

set_policy("package.requires_lock", true)

add_requires("simpleini", "minhook")

-- Available modes: debug, releasedbg, release
add_rules("mode.debug", "mode.releasedbg", "mode.release")
add_rules("plugin.vsxmake.autoupdate")
add_rules("plugin.compile_commands.autoupdate")

target("SavingGrace_Yield_SKSE")
set_kind("shared")
add_deps("commonlibsse-ng")

add_packages("simpleini", "minhook")

add_rules("commonlibsse-ng.plugin", {
  name = "SavingGrace_Yield_SKSE",
  author = "Mem0Real",
  description = "A Saving Grace mod collection that makes npcs yield for real after they surrender."
})

add_files("src/**.cpp")

add_headerfiles("include/**.h", "include/**.hpp")
add_includedirs("include")
set_pcxxheader("include/pch.h")

after_build(function(target)
  local outdir = os.getenv("SKYRIM_MODS_FOLDER") .. "/SavingGrace_Yield_SKSE/SKSE/Plugins"
  os.mkdir(outdir)
  os.cp(target:targetfile(), outdir)
end)

add_defines("NOMINMAX", "_SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING")
