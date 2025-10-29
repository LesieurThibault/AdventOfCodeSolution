#include "problem_1.hpp"
#include <vector>
#include <algorithm>
#include <cmath>
#include <cassert>


int compute_distance_list(FormulationProblem_1 prob)
{
	assert(prob.list_id_1.size() == prob.list_id_2.size());

	int n = prob.list_id_1.size();
	std::sort(prob.list_id_1.begin(), prob.list_id_1.end());
	std::sort(prob.list_id_2.begin(), prob.list_id_2.end());

	int sum = 0;
	for(int i = 0;i < n;i++)
	{
		sum += std::abs(prob.list_id_1[i] - prob.list_id_2[i]);
	}

	return sum;
}