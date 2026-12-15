#pragma once
#include <SFML/Graphics.hpp>
#include "Level0.h"
#include <vector>
#define MOVE_STRAIGHT_COST 10
#define MOVE_DIAGONAL_COST 14

class PathFinding
{
	public:
  PathFinding();
  ~PathFinding();
  void init();

  struct PathNode
  {
	  int x, y;
	float gCost = std::numeric_limits<float>::infinity(); // Cost from start to this node
	float hCost =0.f; // Heuristic cost to goal
  int parentIndex = -1;  
	float fCost() const { return gCost + hCost; } // Total cost
  };
  std::vector<int> grid;
  std::vector<PathNode> grid_path_node;
  int w;
  int h;
  void path_finding_algorithm(Level0& level, int width , int height);
  std::vector<PathNode> FindPath(int startX, int startY, int endX, int endY);
  int getLowestFCostNode(const std::vector<int>& indexList);
  int calculateDistance(
    const PathFinding::PathNode& a, const PathFinding::PathNode& b);
  std::vector<PathFinding::PathNode> calculateDistance(PathNode& endnode);
  std::vector<int> getNeighboursList(int nodeIndex);
  std::vector<PathFinding::PathNode> calculatePath(PathFinding::PathNode& node);
  std::vector<PathNode> openlist;
  std::vector<PathNode> closedlist;

};
