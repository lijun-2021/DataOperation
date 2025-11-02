#pragma once
#include <vector>
#include <filesystem>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <unordered_map>
#include <fstream>

class File {
public:
	// 显示声明文件
	explicit File(const char* p1, const char* p2) noexcept: 
		root_(p1), output_(p2), num_(0) {}
	// 禁用无参构造
	File() = delete;
	// 加载包含文件夹
	bool Load(std::vector<std::string>&&);
	// 读取数据
	void Read(std::string&);
	// 存入hash表
	void Insert(std::string&);
	// 运行入口
	void Run();
	// 输出文件
	void Output() const;
	// 展示信息
	void Display() const;

private:
	/* 根目录 */
	const char* root_;
	/* 输出文件 */
	const char* output_;
	int num_;
	/* 文件夹 */
	std::vector<std::string> dir_;
	/* 数据 */
	std::unordered_map<std::string, std::string> data_;
};