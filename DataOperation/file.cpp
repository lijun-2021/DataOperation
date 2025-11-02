#include "file.h"

namespace fs = std::filesystem;

bool File::Load(std::vector<std::string>&& dirs) {
	// 判断指定文件夹是否存在
	bool flag = std::all_of(dirs.begin(), dirs.end(), [this](std::string obj) {
		return std::filesystem::exists(std::string(root_) + obj);
	});
	// 若指定文件夹不存在，返回异常-1
	if (!flag) {
		return false;
	}
	// 存入加载路径
	for (auto& dir : dirs) {
		dir_.push_back(std::string(root_) + dir);
	}
	return true;
}

void File::Read(std::string& path) {
	for (auto& dir : fs::directory_iterator(path)) {
		if (!dir.is_directory()) {
			continue;
		}
		for (auto& file : fs::directory_iterator(dir.path())) {
			std::string file_name = file.path().filename().string();
			if (file_name == "Dataset.txt") {
				Insert(file.path().string());
			}
		}
	}
}

void File::Insert(std::string& path) {
	std::ifstream ifs(path, std::ios::in);
	
	std::string str;

	while (!ifs.eof()) {
		++num_;
		// 获取一行
		std::getline(ifs, str, '\n');
		// 输入与预测值分隔符位置
		int pos = str.rfind('\t');
		std::pair<std::string, std::string> res = std::make_pair(
			str.substr(0, pos),
			str.substr(pos + 1)
		);
		// 相同输入存储最大值
		if (data_.find(res.first) != data_.end()) {
			//data_[res.first] = std::stof(res.second) > std::stof(data_[res.first]) ?
			//	res.second : data_[res.first];
			//std::cout << data_[res.first] << '\t' << res.second << '\n';
			continue;
		}
		data_.emplace(res.first, res.second);
	}
}

void File::Run() {
	bool enable = Load({ /*"GV",*/ "TSP/1-05-2"/*, "Optim"/*, "Net"*/ });

	if (!enable) {
		std::cerr << "The specified folder does not exist." << std::endl;
		exit(-1);
	}

	for (auto& dir : dir_) {
		Read(dir);
	}
	// 输出数据
	Output();
	// 信息展示
	Display();
}

void File::Output() const {
	bool flag = false;
	std::ofstream ofs(output_, std::ios::out);
	ofs << std::setiosflags(std::ios::fixed) << std::setprecision(2);

	if (!ofs.is_open()) { 
		printf("This file is not exit.");
		exit(-1);
	}

	for (auto& data : data_) {
		if(!flag) {
			flag = true;
		} else {
			ofs << '\n';
		}
		ofs << data.first << '\t' << data.second;
	}
	ofs.close();
}

void File::Display() const {
	std::cout << "All dirs path：" << '\n';

	std::cout << num_ << '\n';
	std::for_each(dir_.begin(), dir_.end(), [](std::string path) {
		std::cout << path << '\n';
	});

	std::cout << "Num：" << data_.size() << std::endl;
}