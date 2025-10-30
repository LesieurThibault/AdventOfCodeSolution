#include "problem_4.hpp"
#include <cassert>
#include <regex>
#include <iostream>

using namespace std;

tuple<int ,vector< vector<bool> > >  find_XMAS(const vector< vector<char> >& matrix_char)
{
	if (matrix_char.size() == 0)
	{
		return tuple<int ,vector< vector<bool> > >(0, vector< vector<bool> >());
	}
	int N1 = matrix_char.size();
	int N2 = matrix_char[0].size();

	for(int i = 0;i < N1;i++)
	{
		assert(matrix_char[i].size() == N2);
	}

	int count = 0;

	vector< vector<bool> > matrix_bool;
    for(int i = 0;i < N1;i++)
    {
        matrix_bool.push_back(vector<bool>());
         for(int j = 0;j < N2;j++)
         {
            matrix_bool[i].push_back(false);
         }
    }

	bool debug = false;
	// Check lines of matrix

	if( debug)
	{
		cout<<"check lines"<<endl;
	}
	for(int i = 0;i < N1;i++)
	{
		string str_test;
		vector < tuple<int,int> > position_char;

		for(int j = 0;j < N2;j++)
		{
			str_test.push_back(matrix_char[i][j]);
			position_char.push_back( tuple<int,int>(i,j) );
		}

		int nb = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
			cout <<str_test<<" : "<<nb;
		}

		reverse(str_test.begin(), str_test.end());  // for string
		reverse(position_char.begin(), position_char.end());  // for vector

		int nb_reversed = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
		cout <<" : "<<nb_reversed<<endl;
		}
	}

	// Check columns of matrix
	if( debug)
	{
		cout<<"check columns"<<endl;
	}
	for(int j = 0;j < N2;j++)
	{
		string str_test;
		vector < tuple<int,int> > position_char;

		for(int i = 0;i < N1;i++)
		{
			str_test.push_back(matrix_char[i][j]);
			position_char.push_back( tuple<int,int>(i,j) );
		}

		int nb = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
			cout <<str_test<<" : "<<nb;
		}

		reverse(str_test.begin(), str_test.end());  // for string
		reverse(position_char.begin(), position_char.end());  // for vector

		int nb_reversed = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
		cout <<" : "<<nb_reversed<<endl;
		}
	}


	// Check diagolal defined by i + j = k
	if( debug)
	{
		cout<<"check diag with i + j = const"<<endl;
	}
	for(int k = 0;k < N1 + N2 - 1;k++)
	{
		string str_test;
		vector < tuple<int,int> > position_char;

		int i_min = max(0,k-N2+1);
		int i_max = k - max(0,k-N1+1);


		for(int i = i_min; i <= i_max;i++)
		{
			int j = k-i;
			str_test.push_back(matrix_char[i][j]);
			position_char.push_back( tuple<int,int>(i,j) );
		}

		int nb = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
			cout <<str_test<<" : "<<nb;
		}

		reverse(str_test.begin(), str_test.end());  // for string
		reverse(position_char.begin(), position_char.end());  // for vector

		int nb_reversed = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
		cout <<" : "<<nb_reversed<<endl;
		}

	}

	// Check diagolal defined by i - j = k
	if( debug)
	{
		cout<<"check diag with i - j = const"<<endl;
	}
	for(int k = 1-N2;k <= N1-1;k++)
	{
		string str_test;
		vector < tuple<int,int> > position_char;

		int i_min = max(0,k);


		for(int x = 0; x < min(N1,N2);x++)
		{
			int i = i_min + x;
			int j = i - k;
			if( !((i < N1 && i >= 0) && (j < N2 && j >= 0)))
			{
				break;
			}

			str_test.push_back(matrix_char[i][j]);
			position_char.push_back( tuple<int,int>(i,j) );
		}
	
		int nb = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
			cout <<str_test<<" : "<<nb;
		}

		reverse(str_test.begin(), str_test.end());  // for string
		reverse(position_char.begin(), position_char.end());  // for vector

		int nb_reversed = check_substring(count, str_test, position_char,matrix_bool);

		if(debug)
		{
		cout <<" : "<<nb_reversed<<endl;
		}

	}





	return tuple<int ,vector< vector<bool> > >(count, matrix_bool);

}


int check_substring(int& count, const string& substring, const vector < tuple<int,int> >& position,vector< vector<bool> >& matrix_bool)
{
	regex pattern("(X)(M)(A)(S)");
    smatch match;

    auto begin = std::sregex_iterator(substring.begin(), substring.end(), pattern);
    auto end = std::sregex_iterator();

	//cout <<substring<<endl;
	int sum = 0;
    for (auto it = begin; it != end; ++it) {
        std::smatch match = *it;
    
		for(int i = 0;i < 4;i++)
		{
			tuple<int,int> pos = position[match.position(i+1)];
			matrix_bool[get<0>(pos)][get<1>(pos)] = true;
		}
		count++;
		sum++;
    }
	return sum;
}
