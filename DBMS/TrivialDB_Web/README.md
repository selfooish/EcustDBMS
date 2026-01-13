# TrivialDB Web API

基于Crow框架的TrivialDB Web API封装，提供HTTP接口执行SQL语句。

## 项目结构

```
TrivialDB_Web/
├── CMakeLists.txt       # 构建配置文件
├── db_api.h             # 数据库API头文件
├── db_api.cpp           # 数据库API实现
├── main.cpp             # Web服务器入口
└── README.md            # 项目说明
```

## 依赖

1. **TrivialDB** - 作为子模块或同级目录
2. **Crow框架** - 用于Web服务器
3. **CMake** - 构建工具
4. **C++17或更高版本** - 编译环境

## 构建步骤

### 1. 准备依赖

确保Crow框架已安装或位于正确位置：

```bash
# 克隆Crow框架（如果尚未安装）
git clone https://github.com/CrowCpp/Crow.git /home/sam/DBMS/crow
```

### 2. 创建构建目录

```bash
mkdir -p build
cd build
```

### 3. 配置CMake

```bash
cmake ..
```

### 4. 编译项目

```bash
make
```

### 5. 运行服务器

```bash
./trivialdb_web
```

服务器将在`http://localhost:8080`启动。

## API接口

### 健康检查

- **URL**: `/api/health`
- **方法**: GET
- **响应**: 
  ```json
  "OK"
  ```

### 执行SQL

- **URL**: `/api/sql`
- **方法**: POST
- **请求体**:
  ```json
  {
    "sql": "SELECT * FROM users;"
  }
  ```
- **响应**:
  ```json
  {
    "result": "查询结果...",
    "error": false
  }
  ```

## 示例使用

使用curl测试API：

```bash
# 健康检查
curl http://localhost:8080/api/health

# 执行SQL
curl -X POST -H "Content-Type: application/json" -d '{"sql": "CREATE DATABASE test_db; USE test_db;"}' http://localhost:8080/api/sql
```

## 注意事项

1. 确保TrivialDB的源代码位于`../TrivialDB-master`目录
2. 本项目使用C++17标准
3. 服务器默认监听8080端口
4. 目前不支持并发请求，因为TrivialDB本身不是线程安全的

## 扩展功能

1. 添加用户认证
2. 支持并发请求处理
3. 实现SQL语法高亮
4. 添加查询历史记录
5. 实现表结构可视化
6. 支持导入导出数据
7. 添加性能监控

## 许可证

MIT License