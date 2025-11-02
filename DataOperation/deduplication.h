#pragma once
/**
 * 数据集融合去重
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <unordered_map>
#include <algorithm>
#include <memory>

using std::vector;
using std::string;
using std::unordered_map;

typedef unsigned int Uint;
typedef unordered_map<string, string> Mymap;
typedef std::shared_ptr<Mymap> MymapPtr;

/** 待融合数据文件名 */  
static const vector<char*> fusion = { "G", "TSP/1-05-2", };
/** 待拷贝数据 */
static vector<string> copy_data;
/** 拷贝次数 */
static const int times = 5;

MymapPtr Deduplication(const string folder_path) {
	// 数据表(hash)
	MymapPtr data = std::make_shared<Mymap>();
	// 数据量
	Uint dataset = 0;
	// 状态相同标签异同
	Uint different = 0;
	// 状态相同标签相同
	Uint same = 0;
	// 计数
	Uint index = 0;

	for(auto it = fusion.begin(); it != fusion.end(); ++it) {
		// 数据集路径
		string path = folder_path + *it + "\\DeleteSameNode.txt";
		// 读取文件流
		std::ifstream ifs(path);
		// 检验
		if (!ifs.is_open()) {
			std::cerr << "Can't open " << *it << " file." << std::endl;
			exit(-1);
		}

		// 数据 -> 字符串
		string data_to_str;

		while (!ifs.eof()) {
			// 计数 + 1
			++index;
			// 单条数据
			std::getline(ifs, data_to_str, '\n');
			// 分割为状态(key)和标签(val)
			int pos = data_to_str.rfind('\t');
			string key = data_to_str.substr(0, pos);  
			string val = data_to_str.substr(pos + 1);

			// 存在则遍历下一条数据
			if (data->find(key) != data->end()) {
				auto h = data->at(key);

				// 统计same和different
				if (std::stof(h) != std::stof(val)) {
					++different;
				} else {
					++same;
				}

				continue;
			}

			// 拷贝大任务数据
			if (index > 10249557) {
				copy_data.push_back(data_to_str);
			}
			data->emplace(key, val); 
			++dataset;
		}
		ifs.close();
	}
	
	std::cout << "Total：" << index << "\n";
	std::cout << "Dataset：" << dataset << "\n";
	std::cout << "Same：" << same << "\n";
	std::cout << "Different：" << different << std::endl;

	return data;
}

/** 去除尾部空格 */
void ExportFinalData(MymapPtr lib, const char* path) {
	// 去重数据输出流
	std::ofstream ofs(path);
	// 元素格式
	ofs << std::setiosflags(std::ios::fixed) << std::setprecision(2);
	
	bool flag = false;

	for (auto it : *lib) {
		if (!flag) {
			flag = true;
		} else {
			ofs << '\n';
		}
		ofs << it.first << '\t' << it.second;
	}

	for (int i = 0; i < times; ++i) {
		for (auto& data : copy_data) {
			ofs << '\n' << data;
		}
	}

	ofs.close();
}
