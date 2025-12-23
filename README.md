# BlockForge / 区块链节点

---

## CHINESE (中文)

BlockForge 是一个完整的模块化区块链节点实现，支持 P2P 通信、交易池和区块挖矿。  
当前版本已模块化：源文件在 `core/`，头文件在 `include/`，编译对象在 `build/`，可执行文件输出至 `out/`。

### 项目结构

```

.
├── core/          # 源代码 (.c)
├── include/       # 头文件 (.h)
├── build/         # 编译生成的对象文件 (.o)
├── out/           # 可执行文件
├── etc/           # 辅助文件（如 chain.dat）
├── Makefile       # 构建系统
└── README.md      # 本文档

````

### 模块说明

1. **crypto** - SHA256 哈希和 hex 编码函数  
2. **block** - 区块结构及操作  
3. **blockchain** - 区块链读写、验证和替换  
4. **mempool** - 待处理交易池和广播逻辑  
5. **p2p** - 节点间通信、消息处理  
6. **mining** - 区块挖矿线程  

### 依赖

- GCC 编译器  
- OpenSSL (`libssl-dev` / `openssl`)  
- POSIX 线程 (`pthread`)  

Ubuntu/Debian 安装依赖：

```bash
sudo apt update
sudo apt install build-essential libssl-dev
````

### 编译与运行

```bash
# 编译项目
make

# 执行节点
./out/BlockForge

# 清理构建文件
make clean
```

### 配置

配置文件：`include/config.h`

* `PORT`：P2P 服务器端口
* `DIFFICULTY`：挖矿难度（前导零字节数量）
* `MAX_MEMPOOL`：交易池最大容量
* `MAX_PEERS`：最大节点数

### 使用说明

节点启动后会自动：

1. 在配置端口启动 P2P 服务器
2. 处理 mempool 中的交易
3. 当有交易时挖矿生成新区块
4. 与其他节点同步区块链

添加节点（peers）请修改 `main()` 函数中的 `peers` 列表。

---

## ENGLISH

BlockForge is a complete modular blockchain node implementation with P2P communication, transaction pool, and block mining.
Current version is modular: source files in `core/`, headers in `include/`, compiled objects in `build/`, executable output to `out/`.

### Project Structure

```
.
├── core/          # Source code (.c)
├── include/       # Headers (.h)
├── build/         # Compiled object files (.o)
├── out/           # Executable
├── etc/           # Auxiliary files (e.g., chain.dat)
├── Makefile       # Build system
└── README.md      # This documentation
```

### Modules

1. **crypto** - SHA256 hash and hex encoding functions
2. **block** - Block structure and operations
3. **blockchain** - Blockchain read/write, verification, replacement
4. **mempool** - Pending transaction pool and broadcasting
5. **p2p** - Node-to-node communication, message handling
6. **mining** - Block mining thread

### Dependencies

* GCC compiler
* OpenSSL (`libssl-dev` / `openssl`)
* POSIX threads (`pthread`)

Install dependencies on Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential libssl-dev
```

### Build & Run

```bash
# Compile the project
make

# Run the node
./out/BlockForge

# Clean build files
make clean
```

### Configuration

Configuration file: `include/config.h`

* `PORT`: P2P server port
* `DIFFICULTY`: Mining difficulty (number of leading zero bytes)
* `MAX_MEMPOOL`: Maximum transaction pool size
* `MAX_PEERS`: Maximum number of peers

### Usage

After starting, the node will automatically:

1. Start a P2P server on the configured port
2. Process transactions from the mempool
3. Mine new blocks when transactions exist
4. Sync with other nodes

To add peers, modify the `peers` list in the `main()` function.