
# # read graph


import networkx as nx

def read_tsp_file(filename):
    """Read TSP file and create NetworkX graph"""
    
    with open(filename, 'r') as f:
        lines = f.readlines()
    
    # Parse the file
    dimension = None
    edge_weight_section_start = False
    matrix = []
    
    for line in lines:
        line = line.strip()
        
        if not line:
            continue
        
        # Get dimension
        if line.startswith('DIMENSION'):
            dimension = int(line.split(':')[1].strip())
        
        # Check if we're in the matrix section
        if line.startswith('EDGE_WEIGHT_SECTION'):
            edge_weight_section_start = True
            continue
        
        # Stop at EOF
        if line.startswith('EOF'):
            break
        
        # Read matrix data
        if edge_weight_section_start and dimension:
            # Parse the row of weights
            row_weights = list(map(int, line.split()))
            matrix.append(row_weights)
            
            # Stop if we have all rows
            if len(matrix) == dimension:
                break
    
    return dimension, matrix

def create_undirected_networkx_graph(matrix, bigm=1e4):
    """Create undirected NetworkX graph from distance matrix"""
    
    G = nx.Graph()
    
    n = len(matrix)
    
    # Add nodes (0-indexed or 1-indexed depending on your preference)
    # TSPLIB nodes are typically 1-indexed, but we'll use 0-indexed for Python
    G.add_nodes_from(range(n))
    
    # Add edges with weights
    for i in range(n):
        for j in range(i + 1, n):  # Only upper triangle for undirected graph
            weight = matrix[i][j]
            # Skip self-loops (typically represented as 1000000 or large value)
            if i != j and weight < bigm:  # Assuming 1000000 represents infinity/no connection
                G.add_edge(i, j, weight=weight)
    
    return G

def create_directed_networkx_graph(matrix, bigm=1e4):
    """Create undirected NetworkX graph from distance matrix"""
    
    G = nx.DiGraph()
    
    n = len(matrix)
    
    # Add nodes (0-indexed or 1-indexed depending on your preference)
    # TSPLIB nodes are typically 1-indexed, but we'll use 0-indexed for Python
    G.add_nodes_from(range(n))
    
    # Add edges with weights
    for i in range(n):
        for j in range(n):  # Only upper triangle for undirected graph
            weight = matrix[i][j]
            # Skip self-loops (typically represented as 1000000 or large value)
            if i != j and weight < bigm:  # Assuming 1000000 represents infinity/no connection
                G.add_edge(i, j, weight=weight)
    
    return G

def every_shortest_path(G):
    return {(src, tgt): nx.single_source_dijkstra(G, src, tgt, weight="weight") 
            for src in G for tgt in G if src != tgt}


# ## undirected


# ### vanila


# filename = "/home/lonely/Desktop/clean codes/clean_compare_d_ud_op/build/instances/tsp/vanila_undirected_tsp_instance_n_10_i_0.tsp"
# dimension, distance_matrix = read_tsp_file(filename)

# print(f"TSP instance with {dimension} nodes")
# print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# # Create NetworkX graph
# G_vanila = create_undirected_networkx_graph(distance_matrix)


# print(f"Nodes: {G_vanila.number_of_nodes()}")
# print(f"Edges: {G_vanila.number_of_edges()}")
# print("Sample edge with weight:", list(G_vanila.edges(data=True))[0])

# print(every_shortest_path(G_vanila))

# # def every_shortest_path(G):
# #     return {(src, tgt): nx.single_source_dijkstra(G, src, tgt, weight="weight") 
# #             for src in G for tgt in G if src != tgt and G.has_edge(src, tgt)}

# # every_shortest_path(G_vanila)






# # ### transformed


# filename = "/home/lonely/Desktop/clean codes/clean_compare_d_ud_op/build/instances/tsp/transformed_undirected_tsp_instance_n_10_i_0.tsp"
# dimension, distance_matrix = read_tsp_file(filename)

# print(f"TSP instance with {dimension} nodes")
# print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# # Create NetworkX graph
# G_ransformed = create_undirected_networkx_graph(distance_matrix, 1e7)


# print(f"Nodes: {G_ransformed.number_of_nodes()}")
# print(f"Edges: {G_ransformed.number_of_edges()}")
# print("Sample edge with weight:", list(G_ransformed.edges(data=True))[0])


# for u, v, data in G_ransformed.edges(data=True):
#     print(f"Edge ({u}, {v}): {data}")



# ## directed


# ### vanila

print("\n\n==========================Directed========================\n\n")

filename = "/home/lonely/Desktop/clean codes/clean_directed_cycle_walk_smooth_analysis/build/instances/20_nodes/directed/cycle_20_nodes_instance_0.tsp"
dimension, distance_matrix = read_tsp_file(filename)

print(f"TSP instance with {dimension} nodes")
print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# Create NetworkX graph
G_vanila = create_directed_networkx_graph(distance_matrix)


print(f"Nodes: {G_vanila.number_of_nodes()}")
print(f"Edges: {G_vanila.number_of_edges()}")
print("Sample edge with weight:", list(G_vanila.edges(data=True))[0])



# def every_shortest_path(G):
#     return {(src, tgt): nx.single_source_dijkstra(G, src, tgt, weight="weight") 
#             for src in G for tgt in G if src != tgt and G.has_edge(src, tgt)}

# every_shortest_path(G_vanila)


def every_shortest_path(G):
    return {(src, tgt): nx.single_source_dijkstra(G, src, tgt, weight="weight") 
            for src in G for tgt in G if src != tgt}

print(every_shortest_path(G_vanila))


### transformed

print("=========transformed==============")
filename = "/home/lonely/Desktop/clean codes/clean_directed_cycle_walk_smooth_analysis/build/instances/20_nodes/directed/walk_20_nodes_instance_0.tsp"
dimension, distance_matrix = read_tsp_file(filename)

print(f"TSP instance with {dimension} nodes")
print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# Create NetworkX graph
G_ransformed = create_directed_networkx_graph(distance_matrix, 1e7)


print(f"Nodes: {G_ransformed.number_of_nodes()}")
print(f"Edges: {G_ransformed.number_of_edges()}")
print("Sample edge with weight:", list(G_ransformed.edges(data=True))[0])


for u, v, data in G_ransformed.edges(data=True):
    print(f"Edge ({u}, {v}): {data}")


# # Models


import numpy as np
import networkx as nx
# import matplotlib.pyplot as plt
from collections import defaultdict
from pprint import pprint
# from scipy.spatial.distance import cdist
from pyomo.environ import *
import pandas as pd
import os
import time
import gc
import json

def createAndSolveModel2MTZ(G, runtime: int = 600, acuracy: float = 0.00001)->int:
    
    # Define the the current directory
    current_dir = os.getcwd() 

    # Preprocss
    # create Treansform graph
    every_shortest_path_in_graph = every_shortest_path(G)

    GT = nx.DiGraph(G)
    # GT.add_nodes_from(G.nodes(data=True))

    # for (src, tgt), (distance, _) in every_shortest_path_in_graph.items():
    #     GT.add_edge(src, tgt, weight=distance)

    # print("GT")
    # pprint(nx.get_edge_attributes(GT, 'weight') )
    # return 0

    # Create model
    model = ConcreteModel()

    # Initialize Sets
    model.V = Set(initialize=list(GT.nodes()))

    model.A = Set(within=model.V * model.V, initialize=list(GT.edges()))

    # Define the number of nodes
    model.n = Param(initialize=len(model.V))
    
    # Convert DataFrame to dictionary for Pyomo Param
    model.d = Param(model.A, initialize=nx.get_edge_attributes(GT, 'weight'))

    # model.pprint()
    # return 0
    
    # Define Variables
    model.x = Var(model.A, domain=Binary)
    model.u = Var(model.V, domain=NonNegativeReals, bounds=(2, model.n))
    # model.y = Var(model.Nodes, domain=Binary)
    # model.t = Var(model.Nodes_Without_S * model.T, domain=Binary)

    # Define Objective Function
    def obj_expression(model):
        return sum(model.x[arc] * model.d[arc] for arc in model.A)

    model.obj = Objective(rule=obj_expression)


    def C1(model, i):
        return sum(model.x[i, j] for j in model.V if (i,j) in model.A) == 1

    model.C1 = Constraint(model.V, rule=C1)

    def C2(model, j):
        return sum(model.x[i, j] for i in model.V if (i,j) in model.A) == 1

    model.C2 = Constraint(model.V, rule=C2)

    def C3(model, i, j):
        if i == model.V.at(1) or j == model.V.at(1) or (i,j) not in model.A:
            return Constraint.Skip
        else:
            return model.u[i] - model.u[j] + (model.n-1) * model.x[i,j] <= model.n-2

    model.C3 = Constraint(model.V, model.V, rule=C3)

    model.u[0].fix(1)

    # Paths to CPLEX versions
    cplex_22_1_path = r'D:\Program Files\IBM\ILOG\CPLEX_Studio221\cplex\bin\x64_win64\cplex'
    cplex_12_8_path = r'D:\Program Files\IBM\ILOG\CPLEX_Studio128\cplex\bin\x64_win64\cplex'
    cplex_path = r'/opt/ibm/ILOG/CPLEX_Studio128/cplex/bin/x86-64_linux/cplex'

    solver = SolverFactory('cplex', executable=cplex_path)

    # # Define the full path for the logfile
    # logfile_path = os.path.join(current_dir, 'solver.log')
    # # print(logfile_path)
    # # return 0


    # Solve the model
    results = solver.solve(
        model, 
        tee=True,
        # keepfiles=True,  # Keep intermediate files created by CPLEX
        # logfile=logfile_path,
        options={
            'timelimit': runtime,  # Time limit in seconds
            'mip tolerances mipgap': acuracy     # Optimality tolerance (gap)
            # 'simplex tolerances feasibility': 1e-6,  # Feasibility tolerance
            # 'simplex tolerances optimality': 1e-6,   # Relative optimality tolerance
            # 'mip tolerances integrality': 1e-5       # Integrality tolerance
        }
    )

    print(results)

    for v in model.component_objects(Var):
        print(f"Variable: {v}.")

        for index in v:
            try:
                if str(v) == 'x':
                    if value(v[index]) > 0:
                        print(f"    {index}= {value(v[index])}") 
                        print(f"    {index}= {every_shortest_path_in_graph[index]}") 
                        
                
                else:
                    print(f"    {index}= {value(v[index])}")

            except:
                print(f"    {index}")
                continue

    obj_value = value(model.obj)
    # Cleanup after solving to free memory
    del model  # Delete model instance
    gc.collect()  # Force garbage collection to free memory

    # # Optionally, remove temporary files
    # import shutil
    # shutil.rmtree(tmpdir)  # Removes the temporary directory and files

    return obj_value


vanila_value = createAndSolveModel2MTZ(G_vanila)
transform_value = createAndSolveModel2MTZ(G_ransformed)
print(f"vanila_value: {vanila_value}")
print(f"transform_value: {transform_value}")

# import numpy as np
# import networkx as nx
# import matplotlib.pyplot as plt
# from collections import defaultdict
# from pprint import pprint
# # from scipy.spatial.distance import cdist
# from pyomo.environ import *
# import pandas as pd
# import os
# import time
# import gc
# import json

# def createAndSolveModel2MTZCycle(G, runtime: int = 600, acuracy: float = 0.1)->int:
    
#     # Define the the current directory
#     current_dir = os.getcwd() 

#     # Preprocss
#     # create Treansform graph


#     GT = nx.DiGraph(G)

#     # print("GT")
#     # pprint(nx.get_edge_attributes(GT, 'weight') )
#     # return 0

#     # Create model
#     model = ConcreteModel()

#     # Initialize Sets
#     model.V = Set(initialize=list(GT.nodes()))

#     model.A = Set(within=model.V * model.V, initialize=list(GT.edges()))

#     # Define the number of nodes
#     model.n = Param(initialize=len(model.V))
    
#     # Convert DataFrame to dictionary for Pyomo Param
#     model.d = Param(model.A, initialize=nx.get_edge_attributes(GT, 'weight'))

#     # model.pprint()
#     # return 0
    
#     # Define Variables
#     model.x = Var(model.A, domain=Binary)
#     model.u = Var(model.V, domain=NonNegativeReals, bounds=(2, model.n))
#     # model.y = Var(model.Nodes, domain=Binary)
#     # model.t = Var(model.Nodes_Without_S * model.T, domain=Binary)

#     # Define Objective Function
#     def obj_expression(model):
#         return sum(model.x[arc] * model.d[arc] for arc in model.A)

#     model.obj = Objective(rule=obj_expression)


#     def C1(model, i):
#         return sum(model.x[i, j] for j in model.V if (i,j) in model.A) == 1

#     model.C1 = Constraint(model.V, rule=C1)

#     def C2(model, j):
#         return sum(model.x[i, j] for i in model.V if (i,j) in model.A) == 1

#     model.C2 = Constraint(model.V, rule=C2)

#     def C3(model, i, j):
#         if i == model.V.at(1) or j == model.V.at(1) or (i,j) not in model.A:
#             return Constraint.Skip
#         else:
#             return model.u[i] - model.u[j] + (model.n-1) * model.x[i,j] <= model.n-2

#     model.C3 = Constraint(model.V, model.V, rule=C3)

#     model.u[0].fix(1)

#     # Paths to CPLEX versions
#     # cplex_22_1_path = r'D:\Program Files\IBM\ILOG\CPLEX_Studio221\cplex\bin\x64_win64\cplex'
#     # cplex_12_8_path = r'D:\Program Files\IBM\ILOG\CPLEX_Studio128\cplex\bin\x64_win64\cplex'
#     cplex_path = r'/opt/ibm/ILOG/CPLEX_Studio128/cplex/bin/x86-64_linux/cplex'

#     solver = SolverFactory('cplex', executable=cplex_path)

#     # # Define the full path for the logfile
#     # logfile_path = os.path.join(current_dir, 'solver.log')
#     # # print(logfile_path)
#     # # return 0


#     # Solve the model
#     results = solver.solve(
#         model, 
#         tee=True,
#         # keepfiles=True,  # Keep intermediate files created by CPLEX
#         # logfile=logfile_path,
#         options={
#             'timelimit': runtime,  # Time limit in seconds
#             'mip tolerances mipgap': acuracy     # Optimality tolerance (gap)
#             # 'simplex tolerances feasibility': 1e-6,  # Feasibility tolerance
#             # 'simplex tolerances optimality': 1e-6,   # Relative optimality tolerance
#             # 'mip tolerances integrality': 1e-5       # Integrality tolerance
#         }
#     )

#     print(results)

#     for v in model.component_objects(Var):
#         print(f"Variable: {v}.")

#         for index in v:
#             try:
#                 if str(v) == 'x':
#                     if value(v[index]) > 0:
#                         print(f"    {index}= {value(v[index])}") 
#                         print(f"    {index}= {every_shortest_path_in_graph[index]}") 
                        
                
#                 else:
#                     print(f"    {index}= {value(v[index])}")

#             except:
#                 print(f"    {index}")
#                 continue

#     obj_value = value(model.obj)
#     # Cleanup after solving to free memory
#     del model  # Delete model instance
#     gc.collect()  # Force garbage collection to free memory

#     # # Optionally, remove temporary files
#     # import shutil
#     # shutil.rmtree(tmpdir)  # Removes the temporary directory and files

#     return obj_value




# # ## undirected


# filename = "instances/10_nodes/tsp/vanila_undirected_tsp_instance_n_10_i_0.tsp"
# dimension, distance_matrix = read_tsp_file(filename)

# print(f"TSP instance with {dimension} nodes")
# print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# # Create NetworkX graph
# G_vanila = create_undirected_networkx_graph(distance_matrix)
# createAndSolveModel2MTZ(G_vanila, runtime=600, acuracy=0.001)



# filename = "instances/10_nodes/tsp/transformed_undirected_tsp_instance_n_10_i_0.tsp"
# dimension, distance_matrix = read_tsp_file(filename)

# print(f"TSP instance with {dimension} nodes")
# print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# # Create NetworkX graph
# G_ransformed = create_undirected_networkx_graph(distance_matrix, 1e7)
# createAndSolveModel2MTZCycle(G_ransformed, runtime=600, acuracy=0.001)


# # ## directed


# filename = "instances/10_nodes/tsp/vanila_directed_tsp_instance_n_10_i_0.tsp"
# dimension, distance_matrix = read_tsp_file(filename)

# print(f"TSP instance with {dimension} nodes")
# print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# # Create NetworkX graph
# G_vanila = create_directed_networkx_graph(distance_matrix)
# createAndSolveModel2MTZ(G_vanila, runtime=600, acuracy=0.001)



# filename = "instances/10_nodes/tsp/transformed_directed_tsp_instance_n_10_i_0.tsp"
# dimension, distance_matrix = read_tsp_file(filename)

# print(f"TSP instance with {dimension} nodes")
# print(f"Distance matrix size: {len(distance_matrix)}x{len(distance_matrix[0])}")

# # Create NetworkX graph
# G_ransformed = create_directed_networkx_graph(distance_matrix, 1e7)
# createAndSolveModel2MTZCycle(G_ransformed, runtime=600, acuracy=0.001)








