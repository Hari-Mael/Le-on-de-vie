env = SConscript("godot-cpp/SConstruct")
env.Append(CPPPATH=["src"])
library = env.SharedLibrary("bin/libparable{}{}".format(env["suffix"], env["SHLIBSUFFIX"]), source=Glob("src/*.cpp"))
Default(library)
