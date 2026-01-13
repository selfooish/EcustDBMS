#include "db_api.h"
#include <cstdio>
#include <cstring>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <streambuf>
#include <memory>
#include <fstream>

// 引入TrivialDB的SQL解析器
#include "../TrivialDB-master/src/parser/execute.h"
// 引入TrivialDB的DBMS类
#include "../TrivialDB-master/src/database/dbms.h"

// 声明run_parser函数（由Bison生成）
extern "C" char run_parser(const char *input);

// 全局变量
std::function<void(const std::string&)> g_output_callback;
std::stringstream g_output_buffer;

// 自定义streambuf用于重定向cout
class CallbackStreamBuf : public std::streambuf {
private:
    std::function<void(const std::string&)> m_callback;
    char m_buffer[4096];

protected:
    int overflow(int c) override {
        if (c != EOF) {
            *pptr() = static_cast<char>(c);
            pbump(1);
        }
        return sync() ? EOF : c;
    }

    int sync() override {
        if (pbase() != pptr()) {
            std::string s(pbase(), pptr() - pbase());
            m_callback(s);
            setp(m_buffer, m_buffer + sizeof(m_buffer) - 1);
        }
        return 0;
    }

public:
    CallbackStreamBuf(std::function<void(const std::string&)> callback) 
        : m_callback(callback) {
        setp(m_buffer, m_buffer + sizeof(m_buffer) - 1);
    }
};

// 重定向printf输出的回调函数
static int printf_callback(const char* format, va_list ap) {
    char buffer[4096];
    int result = vsnprintf(buffer, sizeof(buffer), format, ap);
    
    if (g_output_callback) {
        std::string output(buffer);
        g_output_callback(output);
    }
    
    return result;
}

// 初始化TrivialDB
void init_trivialdb() {
    // 初始化TrivialDB（如果需要）
}

// 清理TrivialDB资源
void cleanup_trivialdb() {
    // 清理TrivialDB资源（如果需要）
}

// 设置输出回调函数
void set_output_callback(std::function<void(const std::string&)> callback) {
    g_output_callback = callback;
}

// 执行SQL语句
void execute_sql(const std::string& sql, std::string& result, bool& error) {
    // 清空结果
    result.clear();
    error = false;
    
    // 创建临时文件用于捕获SELECT查询结果
    std::string temp_filename = "temp_select_output.txt";
    
    // 将SELECT查询的输出重定向到临时文件
    dbms::get_instance()->switch_select_output(temp_filename.c_str());
    
    // 创建临时的输出捕获（用于捕获其他输出）
    std::stringstream temp_buffer;
    auto original_cout_buffer = std::cout.rdbuf();
    auto original_cerr_buffer = std::cerr.rdbuf();
    
    // 重定向cout和cerr
    CallbackStreamBuf cout_buf([&temp_buffer](const std::string& s) { temp_buffer << s; });
    CallbackStreamBuf cerr_buf([&temp_buffer](const std::string& s) { temp_buffer << s; });
    
    std::cout.rdbuf(&cout_buf);
    std::cerr.rdbuf(&cerr_buf);
    
    // 执行SQL语句
    try {
        char ret = run_parser(sql.c_str());
        if (ret != 0) {
            error = true;
        }
    } catch (const std::exception& e) {
        temp_buffer << "[Error] Exception: " << e.what() << std::endl;
        error = true;
    } catch (...) {
        temp_buffer << "[Error] Unknown exception occurred" << std::endl;
        error = true;
    }
    
    // 恢复原始缓冲
    std::cout.rdbuf(original_cout_buffer);
    std::cerr.rdbuf(original_cerr_buffer);
    
    // 恢复SELECT查询的输出到标准输出
    dbms::get_instance()->switch_select_output("stdout");
    
    // 读取临时文件的内容（SELECT查询结果）
    std::ifstream temp_file(temp_filename);
    if (temp_file.is_open()) {
        std::stringstream temp_file_buffer;
        temp_file_buffer << temp_file.rdbuf();
        result = temp_file_buffer.str();
        temp_file.close();
        
        // 删除临时文件
        std::remove(temp_filename.c_str());
    }
    
    // 添加其他输出
    result += temp_buffer.str();
}