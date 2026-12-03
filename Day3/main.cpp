#include<fstream>
#include<cstdio>
#include<vector>

void populateVectorFromFile(std::vector<std::string>&, const char*);
int partOne(std::vector<std::string>&);
int partTwo(std::vector<std::string>&);

/*
 * Puzzle input has '#' character for trees and '.' for empty space
 * Program needs to find how many trees are arranged in a square pattern
 * Part one looks at grid-aligned squares
 * Part two looks for all types of squares
 * */

int main()
{
	std::vector<std::string> trees;
	populateVectorFromFile(trees, "day3Input.txt");

	int grid = partOne(trees);
	int nonGrid = partTwo(trees);

	printf("Total trees: %d + %d = %d\n", grid, nonGrid, grid+nonGrid);
	
	return 0;
}

void populateVectorFromFile(std::vector<std::string>& vec, const char* filename)
{
	std::ifstream file(filename);

	std::string line;
	while (getline(file, line))
		vec.push_back(line);

	file.close();
}
int partOne(std::vector<std::string> &trees)
{
	int totalSquares = 0;
	for (int i = 0; i < trees.size(); i++)
	{
		for (int j1 = 0; j1 < trees[i].size(); j1++)
		{
			if (trees[i].at(j1) != '#')
				continue;
			for (int j2 = j1+1; j2 < trees[i].size(); j2++)
			{
				if (trees[i].at(j2) != '#')
					continue;

				int bottomLineIndex = j2 - j1 + i;
				if (bottomLineIndex >= trees.size())
					continue;

				if (trees[bottomLineIndex].at(j1) == '#' && trees[bottomLineIndex].at(j2) == '#')
					totalSquares++;
			}
		}
	}

	printf("Total trees arranged in a grid-aligned square: %d\n", totalSquares);

	return totalSquares;
}
int partTwo(std::vector<std::string> &trees)
{
	int totalSquares = 0;
	for (int y1 = 0; y1 < trees.size(); y1++)
	{
		for (int x1 = 0; x1 < trees[y1].size(); x1++)
		{
			if (trees[y1].at(x1) != '#')
				continue;

			for (int y2 = y1+1; y2 < trees.size(); y2++)
			{
				for (int x2 = x1+1; x2 < trees[y2].size(); x2++)
				{
					if (trees[y2].at(x2) != '#')
						continue;

					// Check if the 2 other corners of this square have a tree
					int yDiff = y2 - y1;
					int xDiff = x2 - x1;

					// Check if everything is in bounds!
					if (y2+xDiff >= trees.size() || x2-yDiff < 0 || y1+xDiff >= trees.size() || x1 - yDiff < 0)
						continue;

					if (trees[y2+xDiff].at(x2-yDiff) == '#' && trees[y1+xDiff].at(x1 - yDiff) == '#')
						totalSquares++;
				}
			}
		}
	}

	printf("Total trees in a non grid-aligned squares: %d\n", totalSquares);

	return totalSquares;
}
