#include "PathFinding.h"

PathFinding::PathFinding() {}

PathFinding::~PathFinding() {}

void PathFinding::path_finding_algorithm(Level0& level, int width, int height) {

	grid = std::vector<int>(width * height, 0); 
  for (int y = 0; y < height; ++y) {
	for (int x = 0; x < width; ++x) {
	  
		grid[y * width + x] = level.map[y][x]; 
		
	  
	}
  }
  w = width;
  h = height;
  grid_path_node.resize(width * height);
  for (int y = 0; y < height; ++y)
  {
    for (int x =0; x < width; ++x)
    {
      int idx                         = y * w + x;
      grid_path_node[idx].x           = x;
      grid_path_node[idx].y           = y;
      grid_path_node[idx].gCost       = std::numeric_limits<float>::infinity();
      grid_path_node[idx].hCost       = 0.f;
      grid_path_node[idx].parentIndex = -1;
      
    }
  }

}

std::vector<PathFinding::PathNode>
PathFinding::FindPath(int startX, int startY, int endX, int endY)
{
  // bounds check
  if (
    startX < 0 || startY < 0 || endX < 0 || endY < 0 || startX >= w ||
    endX >= w || startY >= h || endY >= h)
  {
    return {};
  }

  
  for (int y = 0; y < h; ++y)
  {
    for (int x = 0; x < w; ++x)
    {
      int idx                         = y * w + x;
      grid_path_node[idx].x           = x;
      grid_path_node[idx].y           = y;
      grid_path_node[idx].gCost       = std::numeric_limits<float>::infinity();
      grid_path_node[idx].hCost       = 0.f;
      grid_path_node[idx].parentIndex = -1;
    }
  }

  int startIdx = startY * w + startX;
  int endIdx   = endY * w + endX;

  // open and closed lists hold indices into grid_path_node
  std::vector<int> openList;
  std::vector<int> closedList;

  
  grid_path_node[startIdx].gCost = 0.f;
  grid_path_node[startIdx].hCost = static_cast<float>(
    calculateDistance(grid_path_node[startIdx], grid_path_node[endIdx]));
  openList.push_back(startIdx);

  while (!openList.empty())
  {
    int currentIdx = getLowestFCostNode(openList);
    if (currentIdx == endIdx)
    {
      
      std::vector<PathNode> path;
      int idx = endIdx;
      while (idx != -1)
      {
        path.push_back(grid_path_node[idx]);
        idx = grid_path_node[idx].parentIndex;
      }
      std::reverse(path.begin(), path.end());
      return path;
    }


    openList.erase(
      std::remove(openList.begin(), openList.end(), currentIdx),
      openList.end());
    closedList.push_back(currentIdx);

    for (int neighbourIdx : getNeighboursList(currentIdx))
    {
     
      if (
        std::find(closedList.begin(), closedList.end(), neighbourIdx) !=
        closedList.end())
        continue;

      float tentativeG =
        grid_path_node[currentIdx].gCost +
        static_cast<float>(calculateDistance(
          grid_path_node[currentIdx], grid_path_node[neighbourIdx]));

      if (tentativeG < grid_path_node[neighbourIdx].gCost)
      {
        grid_path_node[neighbourIdx].parentIndex = currentIdx;
        grid_path_node[neighbourIdx].gCost       = tentativeG;
        grid_path_node[neighbourIdx].hCost =
          static_cast<float>(calculateDistance(
            grid_path_node[neighbourIdx], grid_path_node[endIdx]));

        if (
          std::find(openList.begin(), openList.end(), neighbourIdx) ==
          openList.end())
        {
          openList.push_back(neighbourIdx);
        }
      }
    }
  }

  // no path found
  return std::vector<PathNode>();
}

int PathFinding::getLowestFCostNode(const std::vector<int>& indexList)
{
  int bestIdx    = indexList.front();
  float bestCost = grid_path_node[bestIdx].fCost();
  for (int idx : indexList)
  {
    float cost = grid_path_node[idx].fCost();
    if (cost < bestCost)
    {
      bestCost = cost;
      bestIdx  = idx;
    }
  }
  return bestIdx;
}

int PathFinding::calculateDistance(const PathFinding::PathNode& a, const PathFinding::PathNode& b) {
  int dx = std::abs(a.x - b.x);
  int dy = std::abs(a.y - b.y);
  int remaining = std::abs(dx - dy);
  return MOVE_DIAGONAL_COST * std::min(dx, dy) + MOVE_STRAIGHT_COST * remaining;
  
}


std::vector<PathFinding::PathNode>
PathFinding::calculateDistance(PathNode& endnode)
{
  for (auto& node : grid_path_node)
  {
	node.hCost = calculateDistance(node, endnode);
  }
  return grid_path_node;
}


std::vector<int> PathFinding::getNeighboursList(int nodeIndex)
{
  std::vector<int> neighbours;

  int x = grid_path_node[nodeIndex].x;
  int y = grid_path_node[nodeIndex].y;

  auto isWalkable = [&](int tx, int ty)
  {
    if (tx < 0 || tx >= w || ty < 0 || ty >= h)
      return false;

    return grid[ty * w + tx] == 0;
  };

  auto isSolid = [&](int tx, int ty)
  {
    if (tx < 0 || tx >= w || ty < 0 || ty >= h)
      return false;

    return grid[ty * w + tx] != 0;
  };

  bool grounded = isSolid(x, y + 1);

  if (grounded)
  {
    
    if (isWalkable(x - 1, y) && isSolid(x - 1, y + 1))
      neighbours.push_back(y * w + (x - 1));

   
    if (isWalkable(x + 1, y) && isSolid(x + 1, y + 1))
      neighbours.push_back(y * w + (x + 1));
  }


  if (!isSolid(x, y + 1))
  {
    if (isWalkable(x, y + 1))
      neighbours.push_back((y + 1) * w + x);
  }

 
  if (grounded)
  {
    // up
    if (isWalkable(x, y - 1))
      neighbours.push_back((y - 1) * w + x);

    // up-right
    if (isWalkable(x + 1, y - 1) && isSolid(x + 1, y))
      neighbours.push_back((y - 1) * w + (x + 1));

    // up-left
    if (isWalkable(x - 1, y - 1) && isSolid(x - 1, y))
      neighbours.push_back((y - 1) * w + (x - 1));
  }

  return neighbours;
}

std::vector<PathFinding::PathNode>
PathFinding::calculatePath(PathFinding::PathNode& node)
{
  std::vector<PathNode> path;
  int idx = node.y * w + node.x;
  // add the node itself first
  path.push_back(grid_path_node[idx]);
  int current = grid_path_node[idx].parentIndex;
  while (current != -1)
  {
    path.push_back(grid_path_node[current]);
    current = grid_path_node[current].parentIndex;
  }
  std::reverse(path.begin(), path.end());
  return path;
}


