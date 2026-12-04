#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace ini
{
	using std::string;

	struct Entry {
		string section;
		string key;
		string value;
	};

	std::string trim(const std::string& str)
	{
		size_t first = str.find_first_not_of(" \t\r\n");
		if (first == string::npos) return "";

		size_t last = str.find_last_not_of(" \t\r\n");
		return str.substr(first, last - first + 1);
	}

	std::vector<Entry> parse(const string& filename)
	{
		std::ifstream file(filename);
		std::vector<Entry> entries;

		if (!file)
			exit(1);

		string line;
		string currentSection = "";

		while (std::getline(file, line))
		{
			line = trim(line);
			if (line.empty() || line[0] == ';' || line[0] == '#')
			{
				continue;
			}
			if (line.front() == '[' && line.back() == ']') {
				currentSection = trim(line.substr(1, line.size() - 2));
				continue;
			}

			size_t equals_pos = line.find('=');
			if (equals_pos != std::string::npos) {
				std::string key = trim(line.substr(0, equals_pos));
				std::string value = trim(line.substr(equals_pos + 1));

				entries.push_back({ currentSection, key, value });
			}
		}
		return entries;
	}

	std::string getValue(const std::vector<Entry>& entries,
		const std::string& section,
		const std::string& key,
		const std::string default_value = "")
	{
		for (const auto& entry : entries) {
			if (entry.section == section && entry.key == key)
			{
				return entry.value;
			}
		}
		return default_value;
	}
}