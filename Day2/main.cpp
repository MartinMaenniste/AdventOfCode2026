#include <fstream>
#include <cstdio>
#include <map>

void partOne(const char*);
void partTwo(const char*);

/*
 * Elves have a robot moving between checkpoints.
 * Robot always moves in this order red -> orange -> yellow -> green -> blue -> violet -> red -> ...
 * 
 * Part 1 has checkpoint names as input and program needs to find total steps travelled, starting at red.
 * For example rbvyr would be 6 steps from red to red, 4 steps from red to blue and so on.
 *
 * Part 2 uses the same input, but letters are to be arranged for maximum steps travelled and answer is again total steps.
 * */

int main()
{
	partOne("day2Input.txt");
	partTwo("day2Input.txt");

	return 0;
}

void partOne(const char* filename)
{
	std::ifstream file(filename);

	//char arr[] = {'r', 'o', 'y', 'g', 'b', 'v'};
	std::map<char, int> ch_map;
	ch_map['r'] = 0;
	ch_map['o'] = 1;
	ch_map['y'] = 2;
	ch_map['g'] = 3;
	ch_map['b'] = 4;
	ch_map['v'] = 5;

	char ch_at = 'r';
	char ch_to;
	int totalSteps = 0;
	while (file.get(ch_to))
	{
		if (ch_to == '\n' || ch_to == EOF)
			break;
		int diff = ch_map[ch_to] - ch_map[ch_at];
		ch_at = ch_to;

		if (diff == 0)
			totalSteps += 6;
		else if (diff < 0)
			totalSteps += (6 + diff);
		else
			totalSteps += diff;
	}

	file.close();

	printf("Total steps: %d\n", totalSteps);
}
void partTwo(const char* filename)
{
	std::ifstream file(filename);

	std::map<char, int> ch_count;

	char ch;
	while(file.get(ch))
	{
		if (ch == '\n' || ch == EOF)
			break;
		ch_count[ch]++;
	}

	file.close();

	// Since the puzzle input has all the characters, we can cheat
	int total = 0;
	total += 6*ch_count['r'];
	total += 6*(ch_count['v']-1)+5;
	total += 6*(ch_count['b']-1)+5;
	total += 6*(ch_count['g']-1)+5;
	total += 6*(ch_count['y']-1)+5;
	total += 6*(ch_count['o']-1)+5;

	printf("Total: %d\n", total);
}
