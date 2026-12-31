#pragma once

#include <windows.h>
#include <shlwapi.h>
#include <set>
#include <map>
#include <string>
#include <utility>
#include <vector>

#pragma comment(lib, "shlwapi.lib")

namespace AutoAttachRules
{
inline std::vector<std::wstring> Parse(const std::wstring& text)
{
	std::vector<std::wstring> result;
	size_t start = 0;
	for (size_t i = 0; i <= text.size(); ++i)
	{
		const wchar_t ch = i < text.size() ? text[i] : L'\n';
		if (ch != L'\r' && ch != L'\n') continue;
		std::wstring pattern = text.substr(start, i - start);
		const size_t first = pattern.find_first_not_of(L" \t");
		if (first != std::wstring::npos)
		{
			const size_t last = pattern.find_last_not_of(L" \t");
			pattern = pattern.substr(first, last - first + 1);
			if (!pattern.empty() && pattern[0] != L'#') result.push_back(pattern);
		}
		if (ch == L'\r' && i + 1 < text.size() && text[i + 1] == L'\n') ++i;
		start = i + 1;
	}
	return result;
}

inline bool Matches(const std::wstring& path, const std::vector<std::wstring>& patterns)
{
	for (const auto& pattern : patterns)
		if (PathMatchSpecW(path.c_str(), pattern.c_str())) return true;
	return false;
}

inline bool ClaimLifetime(std::set<std::pair<DWORD, ULONGLONG> >& attempted,
	DWORD pid, ULONGLONG creationTime)
{
	return pid != 0 && creationTime != 0 && attempted.insert(std::make_pair(pid, creationTime)).second;
}

inline void PruneExited(std::set<std::pair<DWORD, ULONGLONG> >& attempted,
	const std::map<DWORD, ULONGLONG>& liveCreationTimes)
{
	for (auto it = attempted.begin(); it != attempted.end(); )
	{
		const auto live = liveCreationTimes.find(it->first);
		if (live == liveCreationTimes.end() || live->second != it->second)
			it = attempted.erase(it);
		else
			++it;
	}
}
}
