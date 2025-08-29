/**
 * COMSC-210 | Lab 2 | Rylan Der
 * IDE used: VS Code
 * (not sure if necessary)
 * 
 * Some super spaghetti code I wrote a while ago for the online Harvard cs50 class (This was before taking COMSC-165). 
 * I don't do that much C++ outside of class (I pretty much only use it for school and leetcode) 
 * 
 * Finds the "condorcet" winner of an election using ranked-choice voting. 
 * 
 * Runs from the command line, where arguments are names of candidates.
 * Then asks for amount of voters, and the ranked-choice votes of each voter.
 * 
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * 
 * Create a Tideman algorithm that produces the condorcet winner of a specified group of candidates given voter preferences.
 * 
 * 1. Compare each pair of candidates and sort by strongest edge
 *  A. Create a list of candidates, pairs, and preferences/edges
 *      candidates[i]: string array stores candidate names
 *      edges: string of edges struct containing index of candidate a and b, as well as value of edge of a over b
 *          *remove elements with negative edge values
 *  B. Sort edges by edge value
 * 
 * 2. Lock in edges in order of strength, as long as locking in a pair does not create a cycle
 *  A. Create array locked_edges
 *  B. Looping through edgea, for each edge:
 *      i) Add edge to locked edges
 *      ii) Verify it doesn't create a cycle
 *          a) dumb solution: Assess winner by removing the loser from candidates[i]; if candidates is empty, it creates a cycle
 * 
 * 3. Assess the winner based on who does not have an edge towards them
 *  A. For each edge remove the loser until one candidate remains
 */

using namespace std;

#include <iostream>



struct Edge {
    int winner, loser, edge_value; //index of winner and loser, value of winner votes - loser votes

};

int get_edge(string candidateA, string candidateB, string** votes, int num_voters, int num_candidates);

void sort_edges(Edge edges[], int low, int high);

string get_winner(Edge locked_edges[], int num_edges, string candidates[], int num_candidates);




int main(int argc, char* argv[]) { //usage: tideman [candidate 1] [candidate 2] [candidate 3] ... [candidate n] (n <= 9)
    //needs input validation
    string candidates[argc-1];

    //populate candidates based on argv[]
    if(argc > 1 && argc < 10) {
        for (int i = 1; i < argc; i++) { //1 to but not including argc; argc = # of candidates+1=final candidate index+2
            candidates[i-1] = argv[i];
        }
    } else {
        cout<<"Invalid number arguments; should be between 1-9 candidates "<<endl;
        return 0;
    }
    //test out candidate names to verify they are correct
    cout<<"Candidate names: ";
    for(string name : candidates) {
        cout<<name<<", ";
    }
    cout<<endl;

    int num_candidates = argc-1, num_voters, num_pairs, num_edges;


    do {
        cout<<"# Voters: ";
        if (cin.fail()) {
            cin.clear();
            cin.ignore(100, '\n');
        }
        cin>>num_voters;
    } while (!cin.good());

    string** votes = new string*[num_voters]; //dumb solution using pointers
    for (int i = 0; i < num_voters; i++) {
        votes[i] = new string[num_candidates];
    }

    /*populate votes based on input
    { 
        {candidateA, candidateC, candidateB}
        {C, B, A}
        ...
        {A, B, C}
    }
    */
    for (int i = 0; i < num_voters; i++) {
        cout<<"Voter "<< i + 1 <<":\n";
            for (int j = 0; j < num_candidates; j++) {
                //adds candidate name of voter i for rank j; error checks cin and if name is in list of candidates
                bool is_valid_name = false;
                do {
                    cout<<"\tRank "<< j + 1 <<": ";

                    if (cin.fail()) { //error checking if cin fails
                        cin.clear();
                        cin.ignore(100, '\n');
                    }
                    cin>>votes[i][j];
                    for (string name : candidates) {
                        if (name == votes[i][j]) {
                            is_valid_name = true;
                        }
                    }
                    if(!is_valid_name) {
                        cout<<"\tValid candidate names: ";
                            for(string name: candidates) {
                                cout<<name<<" ";
                            }
                         cout<<endl;
                    }
                } while (!cin.good() || !is_valid_name);
            }
    }

    //get number of pairs = n-1+n-2+...+n-n = (n/2)(n+1)
    num_edges = num_candidates*(num_candidates-1)/2;
    int current_edge_index = 0;

    //get edges
    struct Edge edges[num_edges];


    //Iterates through each pair and adds edge information to edges
    for (int i = 0; i < num_candidates; i++) { //for each candidate, goes through each following candidate--goes through each pair exactly once
        for (int j = i+1; j < num_candidates; j++) {
            int candidateA=i, candidateB=j;

            edges[current_edge_index].edge_value = get_edge(candidates[candidateA], candidates[candidateB], votes, num_voters, num_candidates);

            //ensures appropriate candidate is added as the winner in case the candidateB passed to get_edge function wins (resulting in negative edge)
            if (edges[current_edge_index].edge_value > 0) {
                edges[current_edge_index].winner = candidateA;
                edges[current_edge_index].loser = candidateB;
            } else {
                edges[current_edge_index].winner = candidateB;
                edges[current_edge_index].loser = candidateA;   
                edges[current_edge_index].edge_value *= -1; //absolute value if the edge is negative
            }

            current_edge_index++; //updates edge index variable each time; max amount should just equal size of the array (if math is right)
        }
    }

    //sort edges [COMPLETE---WORKING]
    struct Edge sorted_edges[num_edges]; //redundant but keep for the sake of readability

    sort_edges(edges, 0, num_edges-1);

    //test verify sorted
    cout<<"\nSorted edge values: ";
    for(int i = 0; i < num_edges; i++) {
        cout<<"\n"<<candidates[edges[i].winner]<<" vs. "<<candidates[edges[i].loser]<<": "<<edges[i].edge_value;
        sorted_edges[i] = edges[i]; //copies edges array to sorted edges arrayl; again, redundant, but i'm lazy to refactor + more readability
    }
    cout<<endl;


    //lock edges & find winner [DEBUG]
    struct Edge locked_edges[num_edges];
    locked_edges[0] = sorted_edges[num_edges-1]; //sorted_edges is from least to greatest; reverse in the locked edges
    
    for (int i = 1; i < num_edges; i++) {
        locked_edges[i] = sorted_edges[num_edges-i-1];

        //verify edge does not create a cycle by seeing if it results in no winner
        if (get_winner(locked_edges, num_edges, candidates, num_candidates) == "") {
            locked_edges[i].winner = -1; //mind the flag, another dum solution
            locked_edges[i].loser = -1;
        }
    }

    //deallocate momery from string** votes --move to wherever necessary
    for (int i = 0; i < num_voters; i++) {
        delete[] votes[i];
    }
    delete[] votes;

    cout<<"The winner is "<<get_winner(locked_edges, num_edges, candidates, num_candidates)<<endl;

    return 0;
}

int partition(Edge edges[], int low, int high) {
    Edge pivot = edges[high]; //pivot at highest value
    int i = low; //lower values than pivot will be placed at i; start from lowest element in array
    for (int j = low; j < high; j++) { //iterate from lowest to (but not including) highest (b/c pivot is @ highest)
        if(edges[j].edge_value < pivot.edge_value) { //swap if the current edge is lower than the pivot edge
            Edge temp = edges[i]; //swap the edges at i (where the lower value is placed) and j
            edges[i] = edges[j];
            edges[j] = temp;
            i++; 
        }
    }
    //after place the pivot at i (in front of all greater values)--swap highest edge at i
    edges[high] = edges[i];
    edges[i] = pivot;
    return i;
}

void sort_edges(Edge edges[], int low, int high) {
    if (low < high) {
        int pivot_index = partition(edges, low, high);

        sort_edges(edges, low, pivot_index-1);
        sort_edges(edges, pivot_index+1, high);
    }
    
}

//returns edge of candidate A over B; 0 if there is no edge; negative if candidate B has an edge over A
int get_edge(string candidateA, string candidateB, string** votes, int num_voters, int num_candidates) { //more efficient to have a preferences array than do this, but it works and i want to give this a go
    int edge = 0;
    //Comb through the list of voters
    for (int i = 0; i < num_voters; i++) {
        /*for each voter, iterates through the list of rankings:
            if candidate A is first, adds one to the edge
            if candidate B is first, subtracts one from the edge
        */
       for (int j = 0;j < num_candidates; j++) {
            if(votes[i][j] == candidateA) {
                edge++;
                break;
            } else if (votes[i][j] == candidateB) {
                edge--;
                break;
            }
       }
    }
    return edge;

}


string get_winner(Edge locked_edges[], int num_edges, string candidates[], int num_candidates) {
    string copy_candidates[num_candidates]; //copies list of candidates so it doesn't affect the original list
    for (int i = 0; i < num_candidates; i++) {
        copy_candidates[i] = candidates[i];
    }

    for (int i = 0; i < num_edges; i++) {
        if (locked_edges[i].loser >= 0) copy_candidates[locked_edges[i].loser] = "";//in the copy, blanks out all losers (i.e. has an arrow pointing to it)
    }

    for (int i = 0; i < num_candidates; i++) {
        if (copy_candidates[i] != "") {
            return copy_candidates[i]; //after blanking out all losers, returns the first candidate it sees; if correct, only one should be the winner
        }
    }

    return ""; //if all are blanked ,returns a blank--indicates a cycle

}