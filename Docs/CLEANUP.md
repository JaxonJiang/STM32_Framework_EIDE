# 一键清理

先停止正在进行的编译，再双击工程根目录的 `clean_project.cmd`。清理结束后按任意键关闭窗口，下次编译会重新生成产物。脚本使用 Windows 自带的 PowerShell，不需要安装 Node.js。

只预览清理范围、不删除文件：在工程根目录的终端执行：

```powershell
.\clean_project.cmd --preview
```

如果不需要窗口停留，也可以直接执行：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\clean_project.ps1
```

| 清理内容 | 用途 |
|---|---|
| `build/` | 所有目标的编译产物和PC测试产物，包括HEX、BIN、ELF |
| `.cache/` | 项目本地缓存 |
| `.vscode/ipch/` | C/C++代码索引缓存 |
| `.eide/*.log` | EIDE日志 |

源码、文档、`.git`、`.eide/eide.yml`、`env.ini`、`files.options.yml`、调试配置、个人状态和备份文件均保留。脚本只按上述固定路径清理，不全盘搜索文件扩展名；发现符号链接或目录联接时停止，不进入其他目录。没有待清理内容时可重复运行。

清理用于删除可重新生成的数据；Git上传时仍使用`.gitignore`过滤未清理的本机状态或备份文件。不应删除整个`.eide`目录。

上传GitHub时，将`clean_project.cmd`、`clean_project.ps1`及本文档一起上传。需要保留固件用于烧录或交付时，先将所需HEX/BIN复制到工程外的归档目录，再清理。
