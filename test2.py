def read_predecessor_matrix(file_path):
    """
    Read the PREDECESSOR_MATRIX_SECTION from the .paths file
    
    Args:
        file_path (str): Path to the .paths file
        
    Returns:
        list: 2D list representing the predecessor matrix
    """
    predecessor_matrix = []
    
    try:
        with open(file_path, 'r') as file:
            lines = file.readlines()
            
            # Find the start of PREDECESSOR_MATRIX_SECTION
            start_index = -1
            for i, line in enumerate(lines):
                if line.strip() == "PREDECESSOR_MATRIX_SECTION":
                    start_index = i + 1
                    break
            
            if start_index == -1:
                raise ValueError("PREDECESSOR_MATRIX_SECTION not found in file")
            
            # Read the matrix lines (until we hit PATH_EXAMPLES_SECTION or EOF)
            i = start_index
            while i < len(lines) and lines[i].strip() != "PATH_EXAMPLES_SECTION" and lines[i].strip() != "EOF":
                line = lines[i].strip()
                if line:  # Skip empty lines
                    # Convert line to list of integers
                    row = [int(x) for x in line.split()]
                    predecessor_matrix.append(row)
                i += 1
                
        return predecessor_matrix
        
    except FileNotFoundError:
        print(f"Error: File '{file_path}' not found")
        return []
    except Exception as e:
        print(f"Error reading file: {e}")
        return []


def create_complete_path(selected_arcs, predecessor_matrix):
    """
    Create a complete path from selected arcs and add intermediate nodes using shortest paths
    
    Args:
        selected_arcs (list): List of tuples representing selected arcs [(i, j), ...]
        predecessor_matrix (list): 2D predecessor matrix for shortest paths
        
    Returns:
        list: Complete path with all intermediate nodes
    """
    if not selected_arcs:
        return []
    
    # Step 1: Reconstruct the main path from selected arcs
    main_path = reconstruct_main_path(selected_arcs)
    if not main_path:
        return []
    
    print(f"Main path from selected arcs: {main_path}")
    
    # Step 2: Add intermediate nodes using shortest paths
    complete_path = add_intermediate_nodes(main_path, predecessor_matrix)
    
    return complete_path

def reconstruct_main_path(selected_arcs):
    """
    Reconstruct the main path from selected arcs (without intermediate nodes)
    """
    if not selected_arcs:
        return []
    
    # Create a dictionary for quick lookup of next node
    next_node = {}
    for i, j in selected_arcs:
        next_node[i] = j
    
    # Find starting node (node that has no incoming edge in the cycle)
    # In a TSP tour, we can start from any node and follow next_node
    start_node = selected_arcs[0][0]
    current = start_node
    path = [start_node]
    visited = set([start_node])
    
    # Follow the path until we complete the cycle
    while len(path) < len(selected_arcs) + 1:
        if current not in next_node:
            print(f"Error: No outgoing edge from node {current}")
            return []
        
        next_n = next_node[current]
        
        # Check for cycles in the main path (should not happen in valid TSP)
        if next_n in visited and next_n != start_node:
            print(f"Warning: Cycle detected at node {next_n}")
            break
        
        path.append(next_n)
        visited.add(next_n)
        current = next_n
        
        # If we returned to start, we have a complete cycle
        if next_n == start_node and len(path) == len(selected_arcs) + 1:
            break
    
    return path

def add_intermediate_nodes(main_path, predecessor_matrix):
    """
    Add intermediate nodes between consecutive nodes in main path using shortest paths
    """
    if len(main_path) < 2:
        return main_path
    
    complete_path = []
    
    # Add the first node
    complete_path.append(main_path[0])
    
    # For each consecutive pair in main path, add intermediate nodes
    for i in range(len(main_path) - 1):
        current_node = main_path[i]
        next_node = main_path[i + 1]
        
        # Get the complete shortest path between current and next node
        shortest_path = reconstruct_path_safe(current_node, next_node, predecessor_matrix)
        
        if shortest_path:
            # Add intermediate nodes (excluding the start node as it's already added)
            complete_path.extend(shortest_path[1:])
        else:
            # If no shortest path found, just add the next node directly
            print(f"Warning: No shortest path from {current_node} to {next_node}")
            complete_path.append(next_node)
    
    return complete_path

def reconstruct_path_safe(source, target, predecessors):
    """
    Safe version to reconstruct path from source to target
    """
    if not predecessors:
        return []
    
    n = len(predecessors)
    if source < 0 or source >= n or target < 0 or target >= n:
        return []
    
    # Check if no path exists
    if predecessors[source][target] == -1:
        return []
    
    # Reconstruct path backwards with cycle detection
    path = []
    current = target
    visited = set()
    
    while current != source:
        if current in visited:
            return []
        visited.add(current)
        
        path.append(current)
        current = predecessors[source][current]
        
        if current == -1:
            return []
    
    path.append(source)
    path.reverse()
    
    return path

def create_vanila_path(selected_arcs):
    path = [selected_arcs[0][0], selected_arcs[0][1]]
    for i in range(1, len(selected_arcs)):
        path.append(selected_arcs[i][1])

    return path






file_path = r"/home/lonely/Desktop/clean codes/clean_directed_cycle_walk_smooth_analysis/build/instances/20_nodes/predecessors_matrix_n_20_i_0.paths"
predecessor_matrix = read_predecessor_matrix(file_path)
print("Predecessor matrix:")
for row in predecessor_matrix:
    print(row)

path = reconstruct_path_safe(0, 2, predecessor_matrix)
print(path)