#!/bin/bash

echo "=== TrivialDB Web 功能测试 ==="
echo

# 测试1：健康检查
echo "1. 健康检查测试"
curl -X GET http://localhost:8080/api/health
echo

# 测试2：创建数据库
echo "\n2. 创建数据库测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"create database test_db;"}' http://localhost:8080/execute_sql
echo

# 测试3：使用数据库
echo "\n3. 使用数据库测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"use test_db;"}' http://localhost:8080/execute_sql
echo

# 测试4：创建表
echo "\n4. 创建表测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"create table users (id int primary key, name varchar(20), age int, email varchar(50));"}' http://localhost:8080/execute_sql
echo

# 测试5：插入数据
echo "\n5. 插入数据测试"
curl -X POST -H "Content-Type: application/json" -d "{\"sql\":\"insert into users (id, name, age, email) values (1, 'Alice', 25, 'alice@example.com');\"}" http://localhost:8080/execute_sql
echo

curl -X POST -H "Content-Type: application/json" -d "{\"sql\":\"insert into users (id, name, age, email) values (2, 'Bob', 30, 'bob@example.com');\"}" http://localhost:8080/execute_sql
echo

curl -X POST -H "Content-Type: application/json" -d "{\"sql\":\"insert into users (id, name, age, email) values (3, 'Charlie', 35, 'charlie@example.com');\"}" http://localhost:8080/execute_sql
echo

# 测试6：查询所有数据
echo "\n6. 查询所有数据测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"select * from users;"}' http://localhost:8080/execute_sql
echo

# 测试7：条件查询
echo "\n7. 条件查询测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"select * from users where age > 28;"}' http://localhost:8080/execute_sql
echo

# 测试8：更新数据
echo "\n8. 更新数据测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"update users set age = 26 where id = 1;"}' http://localhost:8080/execute_sql
echo

# 测试9：再次查询验证更新
echo "\n9. 验证更新结果测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"select * from users where id = 1;"}' http://localhost:8080/execute_sql
echo

# 测试10：删除数据
echo "\n10. 删除数据测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"delete from users where id = 3;"}' http://localhost:8080/execute_sql
echo

# 测试11：再次查询验证删除
echo "\n11. 验证删除结果测试"
curl -X POST -H "Content-Type: application/json" -d '{"sql":"select * from users;"}' http://localhost:8080/execute_sql
echo
echo "\n=== 测试完成 ==="