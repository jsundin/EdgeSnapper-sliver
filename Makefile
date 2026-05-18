all: edgesnapper.x64.dll edgesnapper.x86.dll

edgesnapper.x64.dll: dllwrapper.cpp edgesnapper.cpp
	x86_64-w64-mingw32-g++ -static -static-libgcc -static-libstdc++ -shared dllwrapper.cpp edgesnapper.cpp -o edgesnapper.x64.dll -ldbghelp -lpsapi

edgesnapper.x86.dll: dllwrapper.cpp edgesnapper.cpp
	i686-w64-mingw32-g++ -static -static-libgcc -static-libstdc++ -shared dllwrapper.cpp edgesnapper.cpp -o edgesnapper.x86.dll -ldbghelp -lpsapi

clean:
	rm -f edgesnapper.x64.dll edgesnapper.x86.dll

install: edgesnapper.x64.dll edgesnapper.x86.dll
	mkdir -p ~/.sliver-client/extensions/edgesnapper
	cp edgesnapper.x64.dll edgesnapper.x86.dll extension.json ~/.sliver-client/extensions/edgesnapper
