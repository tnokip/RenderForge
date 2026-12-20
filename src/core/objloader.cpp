#include "../../include/renderer/objloader.hpp"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

namespace rf
{

bool loadOBJ(const std::string &path, Mesh &out)
{
    std::ifstream file(path);
    if(!file)return false;

    std::string line;
    while ( std::getline(file,line))
    {
        std::istringstream ss(line);
        std::string tag;
        ss >> tag;

        if (tag == "v")
        {
            float x, y, z;
            if(!(ss >> x >> y >> z))return false;
            out.vertices.push_back({x,y,z});
        }
        else if (tag == "f")
        {
            std::vector<int> idx;
            std::string token;
            while(ss >> token)
            {
                int i = std::stoi(token.substr(0, token.find('/')));
                if (i < 1) return false;
                idx.push_back(i-1);
            }

            if(idx.size() < 3) continue;

            for (int k : idx)
            {
                if(static_cast<size_t>(k) >= out.vertices.size())return false;
            }

            for (size_t j = 1; j+1<idx.size(); ++j)
            {
                out.faces.push_back({idx[0], idx[j], idx[j+1]});
            }
        }
    }
    return true;
}


            


}

