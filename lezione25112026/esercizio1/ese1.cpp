#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "coda.cpp"

using namespace std;

class Webpage
{
    private:
        const string title;
        const string text;
        vector <const Webpage*> links;
    public:
        Webpage()=delete;   //non diamo la possibilità di creare webpage senza titolo e testo
        Webpage(string t, string tx, vector <const Webpage*> l):title(t),text(tx),links(l){}
        string getTitle() const{return title;}
        string getText() const{return text;}
        const vector <const Webpage*>& getLinks() const {return links;}
        void addLink(const Webpage* nuova){links.push_back(nuova);}
        bool operator==(const Webpage& other) const
        {
            return other.title == this -> title;
        }
        bool operator!=(const Webpage& other) const
        {
            return other.title != this -> title;
        }
};

class Website
{
    private:
        Webpage homepage;
    public:
        Website() = delete;
        Website(const Webpage& hp):homepage(hp){}
        int find_webpage(const Webpage& target) const
        {
            if (target == homepage)
                return 0;
            Queue<pair<const Webpage*, int>> q;
            q.push({&homepage,0});
            vector<const Webpage*> visitati {&homepage};
            while (!q.empty()){
                auto corrente = q.front();
                q.pop();
                const vector<const Webpage*>& links = corrente.first->getLinks();
                for (int i=0; i < links.size(); ++i)
                {
                    const Webpage* next = links[i];
                    if (*next == target)
                        return corrente.second + 1;
                    if (find(visitati.begin(),visitati.end(),next)==visitati.end()) //se next non c'è fino alla fine...
                    {
                        visitati.push_back(next);
                        q.push({next, corrente.second + 1});
                    }
                }
            }
            return -1;
        }
};