#include <crow/crow.h>
#include "db_api.h"

int main() {
    // 初始化TrivialDB
    init_trivialdb();
    
    // 创建Crow应用实例
    crow::SimpleApp app;
    
    // 健康检查路由
    CROW_ROUTE(app, "/api/health")([]() {
        return crow::response(200, "OK");
    });
    
    // SQL执行路由 - 支持/api/sql
    CROW_ROUTE(app, "/api/sql").methods(crow::HTTPMethod::POST)([](const crow::request& req) {
        try {
            // 解析JSON请求
            auto json = crow::json::load(req.body);
            if (!json) {
                return crow::response(400, "Invalid JSON format");
            }
            
            // 获取SQL语句
            std::string sql = json["sql"].s();
            if (sql.empty()) {
                return crow::response(400, "SQL statement is required");
            }
            
            // 执行SQL语句
            std::string result;
            bool error;
            execute_sql(sql, result, error);
            
            // 返回结果
            crow::json::wvalue response;
            response["result"] = result;
            response["error"] = error;
            
            return crow::response(200, response);
        } catch (const std::exception& e) {
            return crow::response(500, std::string("Internal server error: ") + e.what());
        } catch (...) {
            return crow::response(500, "Unknown internal server error");
        }
    });
    
    // SQL执行路由 - 支持/execute_sql
    CROW_ROUTE(app, "/execute_sql").methods(crow::HTTPMethod::POST)([](const crow::request& req) {
        try {
            // 解析JSON请求
            auto json = crow::json::load(req.body);
            if (!json) {
                return crow::response(400, "Invalid JSON format");
            }
            
            // 获取SQL语句
            std::string sql = json["sql"].s();
            if (sql.empty()) {
                return crow::response(400, "SQL statement is required");
            }
            
            // 执行SQL语句
            std::string result;
            bool error;
            execute_sql(sql, result, error);
            
            // 返回结果
            crow::json::wvalue response;
            response["result"] = result;
            response["error"] = error;
            
            return crow::response(200, response);
        } catch (const std::exception& e) {
            return crow::response(500, std::string("Internal server error: ") + e.what());
        } catch (...) {
            return crow::response(500, "Unknown internal server error");
        }
    });
    
    // 根路径路由
    CROW_ROUTE(app, "/")
    ([](const crow::request& req){
        crow::response res;
        std::ifstream in("index.html");  // 修改为当前目录下的相对路径
        if (in) {
            std::stringstream buffer;
            buffer << in.rdbuf();
            res.body = buffer.str();
            res.add_header("Content-Type", "text/html");
            res.code = 200;
        } else {
            // 尝试项目绝对路径作为备选
            std::ifstream alt_in("/workspaces/docker_lin/DBMS/TrivialDB_Web/index.html");
            if (alt_in) {
                std::stringstream buffer;
                buffer << alt_in.rdbuf();
                res.body = buffer.str();
                res.add_header("Content-Type", "text/html");
                res.code = 200;
            } else {
                res.body = "<html><body><h1>Welcome to TrivialDB Web Interface</h1><p>Index.html file not found.</p></body></html>";
                res.add_header("Content-Type", "text/html");
                res.code = 200;  // 返回200而不是404，因为这是一个API服务
            }
        }
        return res;
    });
    
    // 启动服务器
    app.port(8080).multithreaded().run();
    
    // 清理TrivialDB资源
    cleanup_trivialdb();
    
    return 0;
}