#include "Player.hh"



/**
 * Write the name of your player and save this file
 * with the same name and .cc extension.
 */
#define PLAYER_NAME Maat

struct PLAYER_NAME : public Player {

  vector<int> key;
  vector<int> hints;
  vector<bool> used;
  int n_triplets;
  int nums;

  bool is_triplet(int a, int b, int c){
    int A = hints[a];
    int B = hints[b];
    int C = hints[c];
    return (A == B+C) || (B == A+C) || (C == A+B);
  }

  bool code_search(int k){
    if(k == n_triplets) return true;  //all the triplets found

    int i = 0;
    while(i < nums && used[i]) ++i;

    if(i == nums) return false; //code not found
  
    used[i] = true;

    for(int j = i+1; j < nums; ++j){
      if(!used[j]){
        used[j] = true;
        for(int l = j+1; l < nums; ++l){
          if(!used[l]){
            if(is_triplet(i,j,l)){
              used[l] = true;
              key[i] = k;
              key[j] = k;
              key[l] = k;

              if(code_search(k+1)) return true;
              used[l] = false;    //backtracking
            }
          }
        }
        used[j] = false;
     }
    }
    used[i] = false;
    return false;
  }

  vector<int> safety_box_code(int id_box){
    hints = safety_box_hints(id_box);
  
    nums = hints.size();
    n_triplets = nums / 3;

    key = vector<int>(nums);
    used = vector<bool>(nums, false);

    if(code_search(0)){
      return key;
    }

    else{
      return {};
    }
  }

  struct Target {
    char type;  //'b'->box; 'e'->enemy; 'm'->money; 'p'->poison; 'h'->health; 'n'->nothing
    Pos p;
    int dist;
    int first_dir;
  };

  pair<char,int> get_value(Cell c, bool has_poison, int player_id){ 
    bool is_enemy = false;
    if(c.id != -1){
      if(unit(c.id).player != player_id){
        is_enemy = true;
      }
    }    

    if(has_poison && is_enemy) return {'e',1000};
    if(c.money > 0) return {'m',800};
    if(c.poison_kit) return {'p',600};
    if(c.health_kit) return {'h',400};
    if(!has_poison && is_enemy) return {'e',-1000};
    return {'n',0};
  }

  Target search_soldier_target(Pos start, int max_depth, int player_id, bool has_poison){
    vector<vector<bool>> visited (board_rows(), vector<bool>(board_cols(), false));
    queue<pair<Pos, pair<int,int>>> q;
    
    visited[start.i][start.j] = true;

    for(int k = 0; k < 4; ++k){
      Pos next = start + Dir(k);
      if(pos_ok(next) && cell(next).type != Wall && !visited[next.i][next.j]){
        visited[next.i][next.j] = true;
        q.push({next, {1, k}});
      }
    }
    
    Target best_in_layer = {'n',{-1,-1},-1,-1};
    int best_score_layer = 0;
    int current_layer_dist = 1;

    while(!q.empty()){
      Pos curr = q.front().first;
      int dist = q.front().second.first;
      int initial_dir = q.front().second.second;

      if(dist > current_layer_dist){
        if(best_score_layer > 0) return best_in_layer;
        current_layer_dist = dist;
      }

      if(dist > max_depth) return {'n',{-1,-1},-1,-1};

      q.pop();

      Cell c = cell(curr);
      pair<char, int> t_value = get_value(c, has_poison, player_id);
      if(t_value.second > best_score_layer){
        best_score_layer = t_value.second;
        best_in_layer = {t_value.first, curr, dist, initial_dir};
        if(t_value.second >= 1000) return best_in_layer;
      }

      for(int k = 0; k < 4; ++k){
        Pos next = curr + Dir(k);
        if(pos_ok(next) && cell(next).type != Wall && !visited[next.i][next.j]){
          visited[next.i][next.j] = true;
          q.push({next, {dist+1, initial_dir}});
        }
      }
    }

    if(best_score_layer > 0) return best_in_layer;
    return {'n',{-1,-1},-1,-1};
  }

  pair<char,int> get_prof_value(Cell c, int player_id){
    bool is_enemy = false;
    if(c.id != -1){
      if(unit(c.id).player != player_id){
        is_enemy = true;
      }
    }    

    if(c.box != -1) return {'b',10000};
    if(c.money > 0) return {'m',800};
    if(c.poison_kit) return {'p',600};
    if(c.health_kit) return {'h',400};
    if(is_enemy) return {'e',-1000};
    return {'n',0};
  }

  Target search_prof_target(Pos start, int max_depth, int player_id){
    vector<vector<bool>> visited (board_rows(), vector<bool>(board_cols(), false));
    queue<pair<Pos, pair<int,int>>> q;
    
    visited[start.i][start.j] = true;

    for(int k = 0; k < 4; ++k){
      Pos next = start + Dir(k);
      if(pos_ok(next) && (cell(next).type != Wall || cell(next).box != -1) && !visited[next.i][next.j]){
        visited[next.i][next.j] = true;
        q.push({next, {1, k}});
      }
    }
    
    Target best_in_layer = {'n',{-1,-1},-1,-1};
    int best_score_layer = 0;
    int current_layer_dist = 1;

    while(!q.empty()){
      Pos curr = q.front().first;
      int dist = q.front().second.first;
      int initial_dir = q.front().second.second;

      if(dist > current_layer_dist){
        if(best_score_layer > 0) return best_in_layer;
        current_layer_dist = dist;
      }

      if(dist > max_depth) return {'n',{-1,-1},-1,-1};

      q.pop();

      Cell c = cell(curr);
      pair<char,int> t_value = get_prof_value(c, player_id);

      if(t_value.second > best_score_layer){
        best_score_layer = t_value.second;
        char t = t_value.first;
        best_in_layer = {t,curr, dist, initial_dir};
        if(t_value.second >= 10000) return best_in_layer;
      }

      for(int k = 0; k < 4; ++k){
        Pos next = curr + Dir(k);
        if(pos_ok(next) && (cell(next).type != Wall || cell(next).box != -1) && !visited[next.i][next.j]){
          visited[next.i][next.j] = true;
          q.push({next, {dist+1, initial_dir}});
        }
      }
    }

    if(best_score_layer > 0) return best_in_layer;
    return {'n',{-1,-1},-1,-1};
  }

  /**
   * Factory: returns a new instance of this class.
   * Do not modify this function.
   */
  static Player* factory () {
    return new PLAYER_NAME;
  }

  /**
   * Types and attributes for your player can be defined here.
   */

  /**
   * Play method, invoked once per each round.
   */
  virtual void play () {

    //Professor
    int prof = professor(me());

    if(prof != -1){
      Pos prof_pos = unit(prof).pos;

      //First priority: if low health, heal
      if(unit(prof).health < 25 && available_health(me())){
        heal(prof);
        return;
      }

      Target prof_target = search_prof_target(prof_pos, 25, me());

      //If next to a safe, open it
      if(prof_target.type == 'b' && prof_target.dist == 1){
        int id_box = cell(prof_target.p).box;
        vector<int> box_code = safety_box_code(id_box);
        open(prof, box_code, Dir(prof_target.first_dir));
        return; 
      }

      //Move the prof
      int move_dir = prof_target.first_dir;
      if(move_dir != -1){
        move(prof, Dir(move_dir));
        return;
      }
      else{
        int r = random(0,3);
        if(pos_ok(prof_pos + Dir(r)) && cell(prof_pos + Dir(r)).type != Wall){
          move(prof, Dir(r));
          return;
        }
      }
    }

    //Soldiers
    vector<int> s = soldiers(me());

    for(int id : s){
      Unit u = unit(id);

      bool has_poison = (u.poison > 0);

      Target s_target = search_soldier_target(u.pos, 25, me(), has_poison);

      if(s_target.type != 'n'){
        int move_dir = s_target.first_dir;
        if(move_dir != -1){
          move(id, Dir(move_dir));
        }
      }
      else{
        if(!has_poison && available_poison(me()) > 0) charge(id);
        else{
          int r = random(0,3);
          if(pos_ok(u.pos + Dir(r)) && cell(u.pos + Dir(r)).type != Wall){
            move(id, Dir(r));
          }
        }
      }
    }

  }

};


/**
 * Do not modify the following line.
 */
RegisterPlayer(PLAYER_NAME);
 