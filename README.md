# ktypes

`ktypes` 是 kt / km / ks 以及它们的宿主共用的基础类型库。它只提供可在
`-nostdinc -ffreestanding` 环境直接使用的最小类型集合，不依赖任何其他 k*
库，也不依赖 libc。

当前版本：**0.1.0**（contract `ktypes-1`）。

## 内容

`include/ktypes.h` 提供：

- 固定宽度整数：`uint8_t` / `uint16_t` / `uint32_t` / `uint64_t` 和对应有符号类型；
- 大小/指针类型：`size_t`、`ssize_t`、`ptrdiff_t`、`intptr_t`、`uintptr_t`、
  `intmax_t`、`uintmax_t`；
- 地址别名：`vaddr_t`（`uintptr_t`）和 `paddr_t`（`uint64_t`）；
- `bool` / `true` / `false` / `NULL`；
- 宽度限制：`INT*_MIN` / `INT*_MAX` / `UINT*_MAX`、`SIZE_MAX`、
  `PTRDIFF_*`、`INTPTR_*`、`UINTPTR_MAX`、`INTMAX_*`、`UINTMAX_MAX`、
  `SSIZE_MAX`；
- 常用类型宏：`ARRAY_SIZE`、`offsetof`、`container_of`、`MIN` / `MAX` /
  `CLAMP`、`BIT` / `BIT64`、`ALIGN_UP` / `ALIGN_DOWN` / `IS_ALIGNED`、
  `STATIC_ASSERT`，以及 `PACKED` / `ALIGNED` / `NORETURN` / `UNUSED` /
  `WEAK` / `ALIAS` 属性宏。

这些宏带 `#ifndef` 保护，宿主已经定义的宏不会被覆盖。

## 不在本库里的内容

- 架构/ABI 结构，例如 `trap_frame_t`、页表项和 syscall ABI 结构；
- 编译器 varargs 接口（各库自己的 `arg.h` / `ks_arg.h`）；
- 库私有的不透明类型和策略类型，例如 kt 的调度类、km 的 page 类型、ks 的
  host-op 表。

这些类型由所属架构头、宿主或具体库维护；ktypes 只作为它们共同的基础。

## 使用

任何需要基础类型的组件都直接包含：

```c
#include "ktypes.h"
```

编译器搜索路径需要包含 ktypes 的 `include` 目录。以本工作区的并排仓库布局为例，
kt / km / ks 的 Makefile 默认使用：

```text
KTYPES_INCLUDE=../ktypes/include
```

`kt/include/kt/types.h` 和 `km/include/km/types.h` 现在只是各自的兼容包装：
它们包含 `ktypes.h`，并把历史 `KT_*` / `KM_*` 宏映射到 ktypes 宏。ks 的
modular 头和 STB 单头直接依赖 `ktypes.h`。

在 kpm workspace 中，ktypes 是一个没有生成器步骤的包：package manifest 直接把
`include/ktypes.h` 映射为 vendor artifact。kt / km / ks 的 `kpackage.toml`
都声明了：

```toml
[[dependency]]
name = "ktypes"
version = "^0.1"
```

## 构建与验证

```sh
make test     # 编译并运行 freestanding 类型/宏 smoke test
make clean
```

测试使用 `-nostdinc -ffreestanding`，检查类型宽度、签名、限制和常用宏。

## 许可

MIT，见 [LICENSE](LICENSE)。
