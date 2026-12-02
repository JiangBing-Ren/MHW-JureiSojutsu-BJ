// 开发用：读默认配置，按 ConfigText 的排版输出（stdout，LF 换行），用来生成规整的默认配置
#include "../src/config.h"
#include <cstdio>
#include <string>
int main()
{
    Config c = DefaultConfig();
    c.version = kConfigVersion;
    std::string t = ConfigText(c);
    std::string o;
    for (char ch : t) if (ch != '\r') o += ch;
    std::fwrite(o.data(), 1, o.size(), stdout);
    return 0;
}
