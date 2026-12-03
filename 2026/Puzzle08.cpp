import std;

struct CharPairHasher
{
	constexpr size_t operator()(const std::pair<char, char>& p) const { return (static_cast<size_t>(p.first) << 8) | p.second; }
};

int main(int argc, char* argv[])
{
	if (argc < 2)
	{
		std::cout << "Usage: Puzzle08.exe inputFilename\n";
		return -1;
	}
	std::ifstream in(argv[1]);
	if (!in)
	{
		std::cout << std::format("Could not open {}\n", argv[1]);
		return 1;
	}

	size_t result2 = 0;
	std::string line;
	std::unordered_map<char, std::unordered_map<char, int>> part1Mappings;
	std::unordered_map<std::pair<char, char>, std::unordered_map<std::pair<char, char>, int, CharPairHasher>, CharPairHasher> part2Mappings;
	while (std::getline(in, line))
	{
		std::stringstream ss(line);
		char initial, to, previous;
		std::unordered_map<char, int> evolution;
		std::unordered_map<std::pair<char, char>, int, CharPairHasher> pairEvolution1, pairEvolution2;
		ss >> initial >> to;
		evolution[to] = 1;
		std::pair initialPair = { initial, to };
		while (ss >> to)
		{
			++evolution[to];
			if (pairEvolution1.empty())
			{
				++pairEvolution1[{initial, to}];
				++pairEvolution2[{initialPair.second, to}];
			}
			else
			{
				++pairEvolution1[{previous, to}];
				++pairEvolution2[{previous, to}];
			}

			previous = to;
		}
		++pairEvolution1[{previous, initialPair.second}];
		++pairEvolution2[{previous, initialPair.first}];
		if (!part1Mappings.contains(initial))
			part1Mappings[initial] = std::move(evolution);
		if (!part2Mappings.contains(initialPair))
		{
			if (initialPair.first != initialPair.second)
				part2Mappings[initialPair] = std::move(pairEvolution1);
			part2Mappings[{initialPair.second, initialPair.first}] = std::move(pairEvolution2);
		}
	}

	std::unordered_map<char, size_t> population = { { 'A', 1 },{ 'B', 1 } }, next;
	for (int i = 0; i < 7; ++i)
	{
		for (const auto [source, num] : population)
			for (const auto [to, multiple] : part1Mappings[source])
				next[to] += num * multiple;
		std::swap(population, next);
		next.clear();
	}
	auto Accumulator = [](size_t t, const auto& pair) { return t + pair.second; };
	
	std::unordered_map<std::pair<char, char>, size_t, CharPairHasher> pop2 = { { { 'A','B' },1 } }, next2;
	for (int i = 0; i < 21; ++i)
	{
		if (i == 7)
			result2 = std::accumulate(pop2.cbegin(), pop2.cend(), 1ull, Accumulator);
		for (const auto [source, num] : pop2)
			for (const auto& [to, multiple] : part2Mappings[source])
				next2[to] += num * multiple;
		std::swap(pop2, next2);
		next2.clear();
	}

	std::cout << std::format("Part 1: {}\nPart 2: {}\nPart 3: {}\n", std::accumulate(population.cbegin(), population.cend(), 0ull, Accumulator),
							 result2, std::accumulate(pop2.cbegin(), pop2.cend(), 1ull, Accumulator));
	return 0;
}