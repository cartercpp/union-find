#pragma once

#include <array>
#include <stdexcept>
#include <cstddef>

template <std::size_t Size>
class union_find
{
public:

	union_find() noexcept
	{
		for (std::size_t i = 0; i < Size; ++i)
		{
			m_parent[i] = i;
			m_rank[i] = 0;
		}
	}

	std::size_t find(std::size_t index) const
	{
		if (index >= Size)
			throw std::out_of_range{
				"Out of bounds"
			};
		else if (m_parent[index] == index)
			return index;

		const std::size_t result = find(m_parent[index]);
		m_parent[index] = result;

		return result;
	}

	bool connected(
		std::size_t lArg, std::size_t rArg
	) const
	{
		return find(lArg) == find(rArg);
	}

	void merge(std::size_t lArg, std::size_t rArg)
	{
		if ((lArg >= Size) || (rArg >= Size))
			throw std::out_of_range{
				"Out of bounds"
			};

		const std::size_t lArgRoot = find(lArg),
							rArgRoot = find(rArg);

		if (m_rank[lArgRoot] > m_rank[rArgRoot])
			m_parent[rArgRoot] = lArgRoot;
		else
		{
			if (m_rank[lArgRoot] == m_rank[rArgRoot])
				++m_rank[lArgRoot];

			m_parent[lArgRoot] = rArgRoot;
		}
	}

private:

	mutable std::array<std::size_t, Size> m_parent,
										m_rank;
};