#include <iostream>
#include "deduplication.h"
#include "file.h"

/**
 * Input data path and Output data path
 */

/* 数据集路径 */
constexpr auto kInputPath = \
	"D:/SecretFiLe/Code/New_Reachable_Tree/New_Reachable_Tree/data/";
/* 融合数据存放路径 */
constexpr auto kOutputPath = \
	"D:/SecretFiLe/Code/New_Reachable_Tree/New_Reachable_Tree/data/DeleteSameNode.txt";

int main(int argc, char* argv[]) {
	MymapPtr delete_same_node = Deduplication(kInputPath);
	ExportFinalData(delete_same_node, kOutputPath);

	//File file(kInputPath, kOutputPath);
	//file.Run();

	return 0;
}