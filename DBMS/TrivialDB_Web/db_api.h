#ifndef __TRIVIALDB_API__
#define __TRIVIALDB_API__

#include <string>
#include <functional>
#include <fstream>

// 提前声明dbms类
class dbms;

// 初始化TrivialDB
void init_trivialdb();

// 清理TrivialDB资源
void cleanup_trivialdb();

// 执行SQL语句
// sql: 要执行的SQL语句
// result: 输出结果的引用
// error: 是否发生错误的引用
void execute_sql(const std::string& sql, std::string& result, bool& error);

// 设置输出回调函数（用于捕获TrivialDB的输出）
// callback: 回调函数，接收输出字符串
void set_output_callback(std::function<void(const std::string&)> callback);

#endif