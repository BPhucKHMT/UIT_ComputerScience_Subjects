def check_neighbors_same_different_center(grid, row, col):
    if not grid or not grid[0]:
        return False, None, None
    
    working_grid = grid
    adjusted_row = row
    adjusted_col = col
    
    rows = len(working_grid)
    cols = len(working_grid[0])
    
    center_value = working_grid[adjusted_row][adjusted_col]
    
    # Define the 8 directions: up, down, left, right, upleft, upright, downleft, downright
    directions = [
        (-1, 0),   # up
        (1, 0),    # down
        (0, -1),   # left
        (0, 1),    # right
        (-1, -1),  # upleft
        (-1, 1),   # upright
        (1, -1),   # downleft
        (1, 1)     # downright
    ]
    
    neighbor_values = []
    
    # Check each neighbor
    for dr, dc in directions:
        new_row = adjusted_row + dr
        new_col = adjusted_col + dc
        
        # Check if neighbor is within bounds
        if 0 <= new_row < rows and 0 <= new_col < cols:
            neighbor_values.append(working_grid[new_row][new_col])
    
    if len(neighbor_values) < 3:
        return False, center_value, None
        
    # Check if all neighbors have the same value
    first_neighbor = neighbor_values[0]
    if not all(val == first_neighbor for val in neighbor_values):
        return False, center_value, None
    
    # Check if neighbor value is different from center value
    if first_neighbor == center_value: # or len(neighbor_values) < 5:
        return False, center_value, first_neighbor
    
    return True, center_value, first_neighbor


def find_all_matching_positions(grid):
    if not grid or not grid[0]:
        return []
    
    rows = len(grid)
    cols = len(grid[0])
    matching_positions = []
    
    for row in range(rows):
        for col in range(cols):
            is_match, center_val, neighbor_val = check_neighbors_same_different_center(
                grid, row, col)
            if is_match:
                matching_positions.append((row, col, center_val, neighbor_val))
    
    return matching_positions


def analyze_multiple_matches(grid):
    matches = find_all_matching_positions(grid)
    
    if not matches:
        return {
            'total_matches': 0,
            'unique_patterns': []
        }
    
    # Group by center value
    by_center = {}
    for row, col, center_val, neighbor_val in matches:
        if center_val not in by_center:
            by_center[center_val] = []
        by_center[center_val].append((row, col, neighbor_val))
    
    # Group by neighbor value
    by_neighbor = {}
    for row, col, center_val, neighbor_val in matches:
        if neighbor_val not in by_neighbor:
            by_neighbor[neighbor_val] = []
        by_neighbor[neighbor_val].append((row, col, center_val))
    
    # Find unique patterns (center_value -> neighbor_value)
    patterns = set()
    for _, _, center_val, neighbor_val in matches:
        patterns.add((center_val, neighbor_val))
    
    return {
        'total_matches': len(matches),
        'unique_patterns': list(patterns),
        'by_center': by_center,
        'by_neighbor': by_neighbor
    }


def visualize_matches(grid, matches):
    """
    Create a visual representation showing where matches occur.
    
    Args:
        grid: 2D list/array
        matches: list of matching positions from find_all_matching_positions()
    
    Returns:
        2D list with 'X' marking match positions
    """
    if not grid:
        return []
    
    rows = len(grid)
    cols = len(grid[0])
    
    # Create visualization grid
    viz_grid = []
    for i in range(rows):
        viz_row = []
        for j in range(cols):
            viz_row.append('.')  # Default marker
        viz_grid.append(viz_row)
    
    # Mark matching positions
    for row, col, _, _ in matches:
        viz_grid[row][col] = 'X'
    
    return viz_grid


# Example usage and test cases
if __name__ == "__main__":
    print("="*70)
    print("NEIGHBOR CHECKER WITH BORDER FUNCTIONALITY")
    print("="*70)
    
    # Test case 1: Basic grid - compare with/without border
    grid1 = [
        [1, 1, 1],
        [1, 0, 1],
        [1, 1, 1]
    ]
    print("\nðŸ”· TEST CASE 1: Basic Grid - Border Comparison (3x3)")
    print("Original Grid:")
    for i, row in enumerate(grid1):
        print(f"  {row}")
    
    print(">>>>>>>>>>> ", analyze_multiple_matches(grid1))
    
    # Test case 2: Corner and edge positions that were impossible before
    grid2 = [
        [5, 2, 5],
        [2, 2, 2],
        [5, 2, 5]
    ]
    
    print("\nðŸ”¸ TEST CASE 2: Corner/Edge Testing (3x3)")
    print("Grid:")
    for i, row in enumerate(grid2):
        print(f"  {row}")
    
    print(">>>>>>>>>>> ", analyze_multiple_matches(grid2))
    
    
    # Test case 3: Custom border value
    grid3 = [
        [1, 0, 1],
        [0, 0, 0],
        [1, 0, 1]
    ]
    
    print("\nðŸ”¹ TEST CASE 3: Custom Border Values")
    print("Grid:")
    for i, row in enumerate(grid3):
        print(f"  {row}")
    
    print(">>>>>>>>>>> ", analyze_multiple_matches(grid3))
    
    
    # Test case 4: Find all matches with border
    grid4 = [
        [3, 1, 3, 3, 3, 3],
        [1, 1, 3, 5, 3, 3],
        [3, 1, 3, 3, 3, 4],
        [4, 4, 1, 9, 9, 9],
        [0, 4, 3, 9, 7, 9]
    ]
    
    print("\nðŸ”º TEST CASE 4: Multiple Matches with Border (5x5)")
    print("Grid:")
    for i, row in enumerate(grid4):
        print(f"  {row}")
    
    print(">>>>>>>>>>> ", analyze_multiple_matches(grid4))
    
    # Test case 5: Real-world example - Image processing edge detection
    image_data = [
        [100, 50, 100],
        [50,  50,  50],
        [100, 50, 100]
    ]
    
    print("\nðŸ–¼ï¸  TEST CASE 5: Image Processing Example (3x3)")
    print("Image data (pixel intensities):")
    for i, row in enumerate(image_data):
        print(f"  {row}")
    
    print(">>>>>>>>>>> ", analyze_multiple_matches(image_data))
    
    # Test case 6: Visualization comparison
    print("\nðŸŽ¨ TEST CASE 6: Visualization Comparison")
    viz_grid = [
        [2, 1, 2, 1],
        [1, 1, 1, 1],
        [2, 1, 2, 1],
        [1, 1, 1, 1]
    ]
    
    print("Grid:")
    for i, row in enumerate(viz_grid):
        print(f"  {row}")
    
    print(">>>>>>>>>>> ", analyze_multiple_matches(viz_grid))
    
    
    # Test case 7: Corner isolation example
    corner_grid = [
        [9, 0, 9],
        [0, 0, 0],
        [9, 0, 9]
    ]
    
    print("\nðŸ”¥ TEST CASE 7: Corner Isolation Example")
    print("Grid:")
    for i, row in enumerate(corner_grid):
        print(f"  {row}")
        
    print(analyze_multiple_matches(corner_grid))
    