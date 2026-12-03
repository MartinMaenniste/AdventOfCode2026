#include <fstream>
#include <cstdio>
#include <map>

void readMapFromFile(const char*, std::map<int, int>&);
void partOne(std::map<int, int>&);
void partTwo(std::map<int, int>&);

/*
 *	Elves have a list of IDs and need the 3 most occurring (part 1) and 3 least occurring (part 2) IDs in the list
 *	The answer is the 3 IDs multiplied together
*/

int main ()
{
	std::map<int, int> idOccurrences;
	readMapFromFile("day1Input.txt", idOccurrences);

	partOne(idOccurrences);
	partTwo(idOccurrences);

	return 0;
}

void readMapFromFile(const char* filename, std::map<int, int> &map)
{
	std::ifstream file(filename);
	
	std::string line;
	while (getline(file, line))
	{
		map[std::stoi(line)]++;
	}

	file.close();
}
void partOne(std::map<int, int> &idOccurrences)
{

	auto getLargest = [&idOccurrences] ()
	{
		int max_oc = idOccurrences.begin()->first;
		for (auto const& it : idOccurrences)
		{
			if (it.second > idOccurrences[max_oc])
				max_oc = it.first;
		}
		return max_oc;
	};

	int largestNumbers[3];
	int largest = getLargest();
	for (int i = 0; i < 3; i++)
		largestNumbers[i] = largest;

	
	auto getLargestExcept = [&idOccurrences, &largestNumbers] ()
	{
		int max_oc;
		for (auto const& it : idOccurrences)
		{
			bool skip = false;
			for (int i : largestNumbers)
			{
				if (it.first == i || it.second > idOccurrences[i])
				{
					skip = true;
					break;
				}
			}
			if (skip)
				continue;

			max_oc = it.first;
			break;
		}

		for (auto const& it : idOccurrences)
		{
			if (it.second < idOccurrences[max_oc])
				continue;
		
			bool skip = false;
			for (int i : largestNumbers)
			{
				if (it.first == i)
				{
					skip = true;
					break;
				}
			}
			if (!skip)
				max_oc = it.first;	
		}
		return max_oc;
	};

	for(int i = 1; i < 3; i++)
	{
		int largest = getLargestExcept();
		largestNumbers[i] = largest;
	}

	int total = 1;
	for (int i : largestNumbers)
		total *= i;

	printf("IDs with biggest occurrence: ");
	for (int i : largestNumbers)
	{
		printf("(%d, %d) ", i, idOccurrences[i]);
	}
	printf("\nAnswer: %d\n", total);
}

void partTwo(std::map<int, int> &idOccurrences)
{
	auto getSmallest = [&idOccurrences] ()
	{
		int min_oc = idOccurrences.begin()->first;
		for (auto const& it : idOccurrences)
		{
			if (it.second < idOccurrences[min_oc])
				min_oc = it.first;
		}
		return min_oc;
	};

	int smallestNumbers[3];
	int smallest = getSmallest();
	for (int i = 0; i < 3; i++)
		smallestNumbers[i] = smallest;

	
	auto getSmallestExcept = [&idOccurrences, &smallestNumbers] ()
	{
		int min_oc;
		for (auto const& it : idOccurrences)
		{
			bool skip = false;
			for (int i : smallestNumbers)
			{
				if (it.first == i || it.second < idOccurrences[i])
				{
					skip = true;
					break;
				}
			}
			if (skip)
				continue;

			min_oc = it.first;
			break;
		}

		for (auto const& it : idOccurrences)
		{
			if (it.second > idOccurrences[min_oc])
				continue;
		
			bool skip = false;
			for (int i : smallestNumbers)
			{
				if (it.first == i)
				{
					skip = true;
					break;
				}
			}
			if (!skip)
				min_oc = it.first;	
		}
		return min_oc;
	};

	for(int i = 1; i < 3; i++)
	{
		int smallest = getSmallestExcept();
		smallestNumbers[i] = smallest;
	}

	int total = 1;
	for (int const& i : smallestNumbers)
		total *= i;

	printf("IDs with smallest occurrence: ");
	for (int i : smallestNumbers)
	{
		printf("(%d, %d) ", i, idOccurrences[i]);
	}
	printf("\nAnswer: %d\n", total);
}
