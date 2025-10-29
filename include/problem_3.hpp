#include <vector>
#include <tuple>

using namespace std;

struct StateAutomataRule
{
	int id_state;
	vector< tuple<vector<char> , int> > list_outgoing_state;

	StateAutomataRule(int id)
	{
		id_state = id;
	}


};