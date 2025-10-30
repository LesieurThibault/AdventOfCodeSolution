#include <vector>
#include <tuple>
using namespace std;

tuple<int ,vector< vector<bool> > >  find_XMAS(const vector< vector<char> >& matrix_char);

int check_substring(int& count, const string& substring, const vector < tuple<int,int> >& position,vector< vector<bool> >& matrix_bool);
