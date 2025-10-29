#include "problem_2.hpp"
#include <vector>
#include <cmath>
#include <iostream>
#include <tuple>

std::tuple<bool, int, int> determine_safety_report(const std::vector<int>& report)
{
	int trend = 0;

	for(int i = 0;i < report.size()-1;i++)
	{

		int abs_diff = abs(report[i+1] - report[i]);
		if ( abs_diff < 1 || abs_diff > 3 )
		{
			//std::cout<<" : "<<report[i]<<" : "<<report[i+1]<<" case_1 : ";
			return std::tuple<bool, int, int>(false,i, 1);
		}

		

		if(report[i+1] > report[i])
		{
			if(trend < 0)
			{
			//std::cout<<" : "<<" case_2 : ";
			return std::tuple<bool, int, int>(false,i , 2);
			}
			trend = 1;
		}

		if(report[i+1] < report[i])
		{
			if(trend > 0)
			{
			//std::cout<<" : "<<" case_3: ";

			return std::tuple<bool, int, int>(false,i , 3);
			}
			trend = -1;
		}
	}

	return std::tuple<bool, int, int>(true,0, 0);
}