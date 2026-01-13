#include<crow/crow.h>

int main() {
    crow::SimpleApp app;  // 创建 Crow 应用实例

    // 定义路由：访问 / 路径返回 Hello Crow!
    CROW_ROUTE(app, "/")([](){
        return "Hello Crow! Your environment is ready!";
    });

    // 监听 8080 端口，开启多线程运行
    app.port(8080).multithreaded().run();
    return 0;
}
