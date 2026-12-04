# iniparse
A simple C++ INI parser.

To use it, simply download the `ini.h` and paste it into your source folder.
It can't write INI files yet.

```
#include "ini.h"
#include <string>
int main()
{
  auto config = ini::parse("path/to/your/inifile.ini")
  std::string prop = ini::getValue("section", "key", ["fallback"])
}
```
_more to be added later_
