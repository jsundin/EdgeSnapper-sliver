

#include <sstream>
#include <iostream>
#include "windows.h"

 // for reporting output back to sliver
typedef int (*goCallback)(const char*, int);

// from edgesnapper.cpp
int main();

// warning: may contain trace amounts of ai.. or the chunk rather..
class StreamRedirector {
public:
    StreamRedirector()
        : old_cout(std::cout.rdbuf()),
          old_cerr(std::cerr.rdbuf()),
          old_wcout(std::wcout.rdbuf())
    {
        std::cout.rdbuf(cout_buf.rdbuf());
        std::cerr.rdbuf(cerr_buf.rdbuf());
        std::wcout.rdbuf(wcout_buf.rdbuf());
    }

    ~StreamRedirector() {
        std::cout.rdbuf(old_cout);
        std::cerr.rdbuf(old_cerr);
        std::wcout.rdbuf(old_wcout);
    }

    std::string str() const {
        std::string out;

        out += cout_buf.str();
        out += cerr_buf.str();

        std::wstring w = wcout_buf.str();
        out += std::string(w.begin(), w.end());

        return out;
    }

private:
    std::streambuf* old_cout;
    std::streambuf* old_cerr;
    std::wstreambuf* old_wcout;

    std::ostringstream cout_buf;
    std::ostringstream cerr_buf;
    std::wostringstream wcout_buf;
};

extern "C" __declspec(dllexport)
int __cdecl edgesnapper(char *argsBuffer, SIZE_T bufferSize, goCallback callback) {

    StreamRedirector r;

    main();

    const char *output = r.str().data();
    size_t output_len = r.str().size();

    callback(output, output_len);

    return 0;
}

int callbackToLogfile(const char *s, int len) {
    const char *dst = getenv("EDGESNAPPER_LOG");
    if (dst == NULL) {
        dst = "c:\\windows\\temp\\edgesnapper.log";
    }

    FILE *fp = fopen(dst, "wb");
    fputs(s, fp);
    fclose(fp);
    return 0;
}

extern "C" __declspec(dllexport)
int __cdecl edgesnapper_dll() {
    edgesnapper(NULL, 0, callbackToLogfile);
    return 0;
}
