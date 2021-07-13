#include <cstring>
#include <map>
#include <random>
#include <re2/re2.h>
#include <string>
#include <vector>
#include <utility>
#include "wgsl_mutator.h"

#define PROB_CONST  0.3
#define ID_SWAP_PROB  0.5

/**
 * @brief A function that given a set of delimiters, returns a region enclosed by these delimiters. 
 * 
 * @param[in] delims the delimiters of the enclosed region
 * @param[in] s_init the initial string(WGSL code) that will be mutated
 * @return a vector of pairs with all the matches where the first element of the pair
 *         represents the starting index of a match and the second element represents its length
 */
std::vector<std::pair<int,int>> wgsl_regex(std::string delims, std::string s_init){

  std::string t;
  std::vector<std::pair<int,int>> matching_indices;
  re2::StringPiece input(s_init);
  std::string regex_str;
  if(delims[0] == '(' || delims[0] == '[')
    regex_str = "\\" + std::string(1,delims[0]) + "(.*?)" + "\\" + std::string(1,delims[1]);
  
  else{
    if(delims.length() == 2){
      regex_str = std::string(1,delims[0]) + "(.*?)" + std::string(1,delims[1]);
    }
    else if(delims.length() == 4){
      regex_str = delims.substr(0,2) + "(.*?)" + delims.substr(2,2);
    }
  }
  
  re2::RE2 re(regex_str);

  while(re2::RE2::FindAndConsume(&input,re,&t)){
    size_t start_ind = s_init.find(t);
    matching_indices.push_back(std::make_pair(start_ind,t.size()));
  }

  return  matching_indices;
}

/**
 * @brief A function that, given an initial string(valid WGSL code) and a set of delimiters,
 *        generates a new set of strings(valid or invalid WGSL code) by removing the regions
 *        delimited by these set of delimiters, swaps two regions(mostly with the same set
 *        of delimiters, and with a different set of delimiters with a low probability).
 * @param[in] s_init the initial string(WGSL code) that will be mutated
 * @param[in] delimiters   the set of delimiters that will be used to identify enclosed regions.
 */
size_t fuzz_enclosed_regions(uint8_t* s_init, size_t Size,
                          std::vector<std::string>delimiters, std::mt19937 generator){
  std::vector<std::string> res;
  std::string init_program(Size, ' ');
  std::string tmp, sub1, sub2;
  std::vector<std::pair<int,int>> match_inds;
  std::vector<std::vector<std::pair<int, int>>> all_match_inds;

  memcpy(&init_program[0], s_init, Size);
  init_program.erase(std::remove(init_program.begin(), init_program.end(), '\n'), init_program.end());

  // Inter-delimiter operations 
  for(size_t i = 0; i < delimiters.size(); i++){

      match_inds = wgsl_regex(delimiters[i], init_program);
      all_match_inds.push_back(match_inds);

      // Erase the delimited region.
      for(auto m_i:match_inds){
        tmp = init_program;
        tmp.erase(static_cast<size_t>(m_i.first), static_cast<size_t>(m_i.second));
        res.push_back(tmp);
      }

      // Replace the delimited region with another region delimited by the same characters.
      for(size_t j = 0; j < match_inds.size(); j++){
        for(size_t k = j+1; k < match_inds.size(); k++){
          tmp = init_program;
          if((match_inds[k].first < 1) || (match_inds[j].first < 1))
            continue;
          sub2 = tmp.substr(static_cast<size_t>(match_inds[k].first - 1), static_cast<size_t>(match_inds[k].second+2));
          tmp.replace(static_cast<size_t>(match_inds[j].first-1), sub2.size(), sub2);
          res.push_back(tmp);
        }
      }

      for(auto m_i:match_inds){
        tmp = init_program;
        sub1 = tmp.substr(static_cast<size_t>(m_i.first), static_cast<size_t>(m_i.second));
        if(m_i.first < 1)
            continue;    
        
        // Replace a delimited region with its interior
        tmp.replace(static_cast<size_t>(m_i.first-1), sub1.size() + 2, sub1);
        res.push_back(tmp);

        // Pick a random delimiter D and replace D + I + D by D + I + D_1 + D_1 + I + D
        // <--(--)-->
        tmp = init_program;
        std::uniform_int_distribution<int> distribution(0,static_cast<int>(delimiters.size())-1);
        size_t ind = static_cast<size_t>(distribution(generator));
        std::string del = delimiters[ind % (delimiters.size())];
        sub1 = sub1 + del + del + sub1;
        tmp.replace(static_cast<size_t>(m_i.first), sub1.size(), sub1);
        res.push_back(tmp);
      }      
  }

      for(auto m_i:match_inds){
        tmp = init_program;
        
        // If the delimiter doesn't exist go to the next one
        if(m_i.first < 1)
            continue;  

        sub1 = tmp.substr(static_cast<size_t>(m_i.first), static_cast<size_t>(m_i.second));
        // Replace a delimited region with its interior
        tmp.replace(static_cast<size_t>(m_i.first-1),sub1.size() + 2, sub1);
        res.push_back(tmp);

        // Pick a random delimiter D and replace D + I + D by D + I + D_1 + D_1 + I + D
        // <--(--)-->
        tmp = init_program;
        std::uniform_int_distribution<int> distribution(0,static_cast<int>(delimiters.size())-1);
        size_t ind = static_cast<size_t>(distribution(generator));
        std::string del = delimiters[ind % (delimiters.size())];
        sub1 = sub1 + del + del + sub1;
        tmp.replace(static_cast<size_t>(m_i.first), sub1.size(), sub1);
        res.push_back(tmp);
      }
  
  if(res.size() == 0){
    return 0;
  }

	std::uniform_int_distribution<int> distribution(0, static_cast<int>(res.size())-1);
  size_t ind = static_cast<size_t>(distribution(generator));
  std::string tmp1 = res[ind];
  memcpy(s_init, tmp1.c_str(), tmp1.size());
  
  return tmp1.size();
}

/**
 * @brief A function that, given an initial string(valid WGSL code), finds all the identifiers
 *        in the string and mutates it by swapping two identifiers or an identifier with a literal etc.
 * @param[in] s_init the initial string(WGSL code) that will be mutated
 * @param[in] Size   the size of the initial string
 * @return a set of strings(valid or invalid WGSL code) that will be generated by performing a
 *         series of mutations to the original string.
 * @note We don't check that the identifiers that are swapped have the same type, so the resulting
 *       WGSL code may be invalid.
 */
size_t fuzz_identifiers(uint8_t* s_init, size_t Size, std::mt19937 generator){
  
  // Global identifiers are preceeded by var while local identifiers by let.
  // Swapping two local variables(preceeded by let) would likely result in errors
  // and it wouldn't make too much sense in general. Hence, we only try to swap
  // identifiers preceeded by var.
  std::vector<std::string> res;
  std::string tmp;

  // Identifiers start with var
  std::string substr = "var";
  std::vector<size_t> ids_pos;
  std::string init_program(Size,' ');
  memcpy(&init_program[0], s_init, Size);
  size_t pos = init_program.find(substr, 0);

  // Finds the position of all the "var" keywords in the code
  while(pos != std::string::npos){
    ids_pos.push_back(pos);
    pos = init_program.find(substr, pos+1);
  }

  // Swap two identifiers randomly with a certain probability
  while(true){
    std::uniform_real_distribution<double> distribution(0, 1);
    double r = distribution(generator);
    if(r < PROB_CONST)
      break;
    
    for(size_t i = 0; i < ids_pos.size(); i++){
      for(size_t j = i+1; j < ids_pos.size(); j++){
        tmp = init_program;

        // id_pos1 is the start of the "var" keyword.
        // To get to the identifier we skip 4 characters(including a space in between)
        size_t id_pos1 = ids_pos[i] + 4;
        size_t id_pos2 = ids_pos[j] + 4;
        std::string id1 = tmp.substr(id_pos1, tmp.find(' ', id_pos1));
        std::string id2 = tmp.substr(id_pos2, tmp.find(' ', id_pos2));
        tmp.replace(id_pos2, id2.length(),id1);
        tmp.replace(id_pos1, id1.length(), id2);
        res.push_back(tmp);
      }
    }
  }

  // Replace an identifier by another randomly with a certain probability
  while(true){
    std::uniform_real_distribution<double> distribution(0, 1);
    double r = distribution(generator);
    if(r < ID_SWAP_PROB)
      break;
    
    for(size_t i = 0; i < ids_pos.size(); i++){
      for(size_t j = i+1; j < ids_pos.size(); j++){
        tmp = init_program;
        size_t id_pos1 = ids_pos[i] + 4;
        size_t id_pos2 = ids_pos[j] + 4;
        std::string id1 = tmp.substr(id_pos1, tmp.find(' ', id_pos1));
        std::string id2 = tmp.substr(id_pos2, tmp.find(' ', id_pos2));
        tmp.replace(id_pos1, id1.length(), id1);
      } 
    }
  }
  
  std::uniform_int_distribution<int> distribution(0,static_cast<int>(res.size()-1));
  size_t ind = static_cast<size_t>(distribution(generator));
  
  std::string tmp1 = res[ind];
  memcpy(s_init, tmp1.c_str(), tmp1.size());

  return tmp1.size();
}

/**
 * @brief A function that, given an initial string(valid WGSL code), finds all the literals
 *        in the string and mutates it by swapping a string with a special value(0, 1, -1, Inf, NaN)
 * @param[in] s_init the initial string(WGSL code) that will be mutated
 * @param[in] Size   the size of the initial string
 * @return a set of strings(valid or invalid WGSL code) that will be generated by performing a
 *         series of mutations to the original string.
 */
size_t fuzz_literals(uint8_t* s_init, size_t Size, std::mt19937 generator){
  std::vector<std::string> res;
  std::string t;

  // Literals are digits followed by whitespace, - or (.
  re2::RE2 re("([ -(]\\d+)");
  std::vector<size_t> literal_indices;
  std::string init_program(Size, ' ');
  memcpy(&init_program, s_init, Size);
  re2:: StringPiece input(init_program);
  std::string tmp;

  // Need to insert the values for INT_MAX and INT_IN
  std::string special_values[5] = {"0", "1", "-1", "Inf","NaN"};
  size_t special_values_size = sizeof(special_values)/sizeof(special_values[0]);

  // searches for a number preceeded by (, whitespace or -
  // and considers it as a literal.
  while(re2::RE2::FindAndConsume(&input,re,&t)){
    size_t start_ind = init_program.find(t);
    literal_indices.push_back(start_ind);
  }

  while(true){
    std::uniform_real_distribution<double> distribution(0, 1);
    double r = distribution(generator);
    if(r < PROB_CONST)
      break;

    for(auto l_i:literal_indices){
      tmp = init_program;
      std::string lit = tmp.substr(l_i, tmp.find(' ', l_i));      
      // Draw a special value randomly and assign its value to the literal
      std::uniform_int_distribution<int> dist(0,static_cast<int>(special_values_size-1));
      size_t ind = static_cast<size_t>(dist(generator));
      tmp.replace(l_i, lit.length(), special_values[ind]);
    }
  }
  
  std::uniform_int_distribution<int> distribution(0,static_cast<int>(res.size())-1);
  size_t ind = static_cast<size_t>(distribution(generator));
  std::string tmp1 = res[ind];
  memcpy(s_init, tmp1.c_str(), tmp1.size());
  
  return tmp1.size();
}
