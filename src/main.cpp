#include <iostream>
#include <cassert>
#include <tuple>
#include <vector>
#include <regex>
#include <stdlib.h>
#include <cassert>

#include "problem_1.hpp"
#include "problem_2.hpp"
#include "problem_3.hpp"
#include "problem_4.hpp"

using namespace std;

int main() {
  

    ////////////   PROBLEM 1 ////////////////////
    cout <<"#### PROBLEM 1 ####"<<endl;

    FormulationProblem_1 prob_1; 
    prob_1.list_id_1 = {3, 4, 2, 1, 3, 3};
    prob_1.list_id_2 = {4, 3, 5, 3, 9, 3};
    assert(prob_1.list_id_1.size() == prob_1.list_id_2.size());
    
    int distance = compute_distance_list(prob_1);

    cout <<"list 1 : ";
    for(int i = 0;i < prob_1.list_id_1.size();i++)
    {
        cout<<prob_1.list_id_1[i]<<" ";
    }
    cout<<endl;

    cout <<"list 2 : ";
    for(int i = 0;i < prob_1.list_id_2.size();i++)
    {
        cout<<prob_1.list_id_2[i]<<" ";
    }
    cout<<endl;
    
    cout <<"distance : "<<distance<<endl;



    ////////////   PROBLEM 2 ////////////////////
    cout <<"\n#### PROBLEM 2 ####"<<endl;

    std::vector<std::vector<int>> reports = 
    {{7, 6, 4, 2, 1},
    {1, 2, 7, 8, 9},
    {9, 7, 6, 2, 1},
    {1, 3, 2, 4, 5},
    {8, 6, 4, 4, 1},
    {1, 3, 6, 7, 9}};

    int number_safe = 0;
    for (int i = 0;i < reports.size();i++)
    {
        for (int j = 0;j < reports[i].size();j++)
        {
            cout <<reports[i][j]<<" ";
        }
        std::tuple<bool, int, int> result = determine_safety_report(reports[i]);
        bool safe = std::get<0>(result); 
        int position = std::get<1>(result); 
        int reason = std::get<1>(result); 

        if (safe)
        {
            cout <<" safe"<<endl;
            number_safe++;
        }else
        {
            cout <<" unsafe because of position ("<<position+1 << " , "<< position+2 <<")"<<endl;
        }
    }
     cout <<" There are "<< number_safe <<" reports"<<endl;

    ////////////   PROBLEM 3 ////////////////////
    cout <<"\n#### PROBLEM 3 ####"<<endl;


    {

    string regex = "mul\\(([0-9]{1,3}),([0-9]{1,3})\\)";

    std::string text = "xmul(2,4)%&mul[3,7]!@^do_not_mul(5,5)+mul(32,64]then(mul(11,8)mul(8,5))";
    std::regex pattern(regex);
    std::smatch match;

    auto begin = std::sregex_iterator(text.begin(), text.end(), pattern);
    auto end = std::sregex_iterator();

    cout <<text<<endl;

    // Loop through all matches
    int sum = 0;
    for (auto it = begin; it != end; ++it) {


        std::smatch match = *it;
        cout <<"matching : "<<match[0].str()<<endl;
    
        int a = stoi(match[1].str());
        int b = stoi(match[2].str());

        sum += a*b;




    }
    cout <<"Sum of all multiplication : "<<sum<<endl;
    
    }

    ////////////   PROBLEM 4 ////////////////////
    cout <<"\n#### PROBLEM 4 ####\n"<<endl;

    {
    string flat_char_array = "MMMSXXMASMMSAMXMSMSAAMXSXMAAMMMSAMASMSMXXMASAMXAMMXXAMMXXAMASMSMSASXSSSAXAMASAAAMAMMMXMMMMMXMXAXMASX";
    int N1 = 10;
    int N2 = 10;

    assert(N1*N2 <= flat_char_array.length());

    vector< vector<char> > matrix_char;
    for(int i = 0;i < N1;i++)
    {
        matrix_char.push_back(vector<char>());
         for(int j = 0;j < N2;j++)
         {
            matrix_char[i].push_back( flat_char_array[N2*i + j]);
         }
    }

    for(int i = 0;i < N1;i++)
    {
         for(int j = 0;j < N2;j++)
         {
            cout<<matrix_char[i][j];
         }
         cout<<endl;
    }

    tuple<int ,vector< vector<bool> > > Retour = find_XMAS(matrix_char);

    cout<<" \n shape solution\n"<<endl;

    for(int i = 0;i < N1;i++)
    {
         for(int j = 0;j < N2;j++)
         {
            if (get<1>(Retour)[i][j])
            {
                cout<<matrix_char[i][j];
            }else
            {
                cout<<'.';
            }
         }
         cout<<endl;
    }

    
    cout <<"\n There are "<<get<0>(Retour)<<" XMAS  "<<endl;


    }
    
    
    
    cin.get();
    return 0;

}