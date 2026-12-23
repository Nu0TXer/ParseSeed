# ParseSeed

**一门基于 Flex 与 Bison 的轻量级整数编程语言**

[English](README.md) | 简体中文

ParseSeed 使用 C 语言实现，包含由 GNU Flex 生成的词法分析器、由 GNU Bison 生成的语法分析器、抽象语法树（AST）以及基于 AST 的解释执行器。

项目采用简洁的类 C 语法，展示源代码如何经过**词法分析 → 语法分析 → AST 构建 → 解释执行**，并将不同阶段设计为相对独立的模块。

## 功能特性

- 使用 `input`、`let`、`print` 完成整数输入、变量赋值和结果输出
- 支持加法 `+`、减法 `-`、乘法 `*` 及括号表达式
- 支持变量和 `//` 单行注释
- 支持输出带有源代码行号的 Token 表
- 通过 Bison 语义动作生成 AST，并以缩进形式展示
- 使用简单符号表管理变量，递归遍历 AST 完成表达式求值
- 提供基础的词法错误、语法错误和运行时错误提示

## 运行环境

- Linux（Ubuntu x86-64）
- GCC 或其他支持 C11 的编译器
- GNU Flex
- GNU Bison
- GNU Make

Ubuntu / Debian 可使用以下命令安装依赖：

```bash
sudo apt update
sudo apt install -y build-essential flex bison make
```

## 获取与构建

```bash
git clone https://github.com/Nu0TXer/ParseSeed.git
cd ParseSeed
make
```

构建过程先根据 `syntax.y` 生成 `syntax.tab.c`、`syntax.tab.h`，再根据 `lexical.l` 生成 `lexical.yy.c`，最终通过 GCC 编译链接得到 `parseseed` 可执行文件。

清理构建产物：

```bash
make clean
```

## 快速开始

示例文件 `sample.pseed`：

```text
input x;
input y;
let result = x + y * 2;
print result;
print (x - y) * 3;
```

**查看词法分析结果：**

```bash
./parseseed --tokens sample.pseed
```

输出 Token 的行号、类别和原始文本。

**查看抽象语法树：**

```bash
./parseseed --ast sample.pseed
```

输出 `INPUT`、`LET`、`PRINT`、`BINARY`、`VARIABLE`、`NUMBER` 等节点及其层次关系。

**解释执行源程序：**

```bash
./parseseed --run sample.pseed
```

依次输入 `4` 和 `7`，计算输出为：

```text
18
-9
```

也可以通过管道提供输入：

```bash
printf '4\n7\n' | ./parseseed --run sample.pseed
```

实际终端输出还包含 `input x:`、`input y:` 等输入提示。

## 语言语法

ParseSeed 只定义三种基本语句：

| 语句 | 示例 | 功能 |
| --- | --- | --- |
| 输入 | `input x;` | 读取整数并存入变量 |
| 赋值 | `let a = x + 5;` | 求值并存入变量 |
| 输出 | `print a * 2;` | 求值并输出整数 |

简化的 EBNF 文法如下：

```ebnf
program     = { statement } ;
statement   = "input", identifier, ";"
            | "let", identifier, "=", expression, ";"
            | "print", expression, ";" ;
expression  = term, { ("+" | "-"), term } ;
term        = primary, { "*", primary } ;
primary     = integer | identifier | "(", expression, ")" ;
```

- 标识符匹配 `[A-Za-z_][A-Za-z0-9_]*`。
- 非负整数字面量匹配 `[0-9]+`。
- 乘法优先于加减法，相同优先级的二元运算按左结合方式解析。
- 括号可以改变运算顺序。
- 当前不支持一元负号、除法或浮点数字面量；可以用 `0 - 5` 表示负数计算。

## 实现原理

```text
              .pseed 源程序
                    |
                    v
           Flex 词法分析 (yylex)
                    |
              Token 序列
                    |
                    v
          Bison 语法分析 (yyparse)
                    |
             AST 抽象语法树
                 /       \
                v         v
         --ast 打印    --run 解释执行
                          |
                    变量符号表 + 求值
```

1. **词法分析：** `lexical.l` 使用正则表达式定义 Token，Flex 生成扫描器函数 `yylex()`；`--tokens` 直接输出词法单元表。
2. **语法分析：** `syntax.y` 使用上下文无关文法描述语句结构，Bison 生成 `yyparse()`；归约时调用 AST 构造函数。
3. **AST：** `node.h`、`node.c` 实现输入、赋值、输出、数字、变量和二元运算节点；多条语句通过 `next` 指针连接。
4. **解释执行：** `ast_execute()` 顺序处理语句，递归计算表达式，并利用固定容量的变量符号表保存整数值。

**说明：** `--run` 模式解释执行 AST，并不将 `.pseed` 文件编译成独立的汇编程序或机器码。

## 运行测试

执行自动化检查：

```bash
bash tests/smoke.sh
```

测试涵盖 Token 输出、AST 输出、算术表达式优先级，以及语法错误、非法字符和未定义变量的错误处理。

也可以逐项运行：

```bash
./parseseed --run priority.pseed
./parseseed --ast invalid.pseed
./parseseed --tokens lexical_error.pseed
./parseseed --run undefined.pseed
```

其中后三个样例刻意包含错误，预期产生错误信息并返回非零退出状态。

## 项目结构

| 文件 | 用途 |
| --- | --- |
| `lexical.l` | Flex 词法规则与 Token 输出 |
| `syntax.y` | Bison 文法与 AST 语义动作 |
| `node.h`、`node.c` | AST 结构、递归求值与内存管理 |
| `main.c` | 命令行入口与模式选择 |
| `Makefile` | 构建词法/语法分析器和可执行程序 |
| `*.pseed` | 示例程序及异常测试样例 |
| `tests/smoke.sh` | 自动化冒烟测试 |
| `.github/workflows/ci.yml` | GitHub Actions 构建与测试 |

## 当前限制

ParseSeed 目前仅支持整数表达式与三种基本语句，解释器最多保存 128 个不同变量；整数字面量转换和算术运算尚未全面处理整数越界与溢出。语法分析器提供基础错误提示，但没有复杂的错误恢复功能，也未实现函数、循环或类型系统。

## 开源许可证

本项目采用 [MIT License](LICENSE) 开源。
