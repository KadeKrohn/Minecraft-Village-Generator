# Task A:
## Component 1 - Plot generation
**Test 1**: Generating valids plots
**Description**: Testing generating plots on water
**Setup**: {x = 100, z = 100, village_size = 100} {world seed = 1, test mode = 0}
**Expected Output**: no plots will generate, as valid plots cannot be more than 15% water by area
**Result**: no plots are generated, program behaves as expected

**Test 2**: No plots
**Description**: running main (sans find_plots) without any plots (plots the vector is declared but empty)
**Setup**: {x = 300, z = -400, village_size = 100} {world seed = 1, test mode = 0}
**Expected Output**: the program skips the rest of the code and outputs an error message
**Result**: program does not execute the remainer of the code and outputs "NO PLOTS GENERATED"

**Test 3**: Empty village
**Description**: calling find_plots with an empty village
**Setup**: {x = 0, z = 0, village_size = 0} {world seed = 1, test mode = 0}
**Expected Output**: no plots will be created but program will not crash
**Result**: no plots are generated, code continues, error message output (code intentionaly stopped by main), method doesn't crash

***Test 4**: Plot spacing — ensure plots do not overlap
**Description**: tests that generated plots do not intersect each other beyond border size
**Setup**: {x = -200, z = 800, village_size = 100} {world seed = 1, test mode = 0}
**Expected Output**: every plot’s origin/bound values are unique and satisfy spacing rules
**Result**: no plot overlap detected, behavior matches expected

**Test 5**: Randomization — identical input, same seed
**Description**: check consistent plot generation for same seed and coordinates
**Setup**: Run find_plots twice with identical values: {x = 300, z = 300, village_size = 100, world seed = 1}
**Expected Output**: results are deterministic; both runs return identical plots
**Result**: outputs match exactly

## Component 2 - Terraforming

**Test 1**: Terraforming valid plot
**Description**: terraforming a valid plot
**Setup**: {x = 300, z = -400, village_size = 100} {world seed = 1, test mode = 0}
**Expected Output**: platform is buit that extends from origin to bound and from the lowest y in the plot area, to the highest, and area surrounding the plot is terraformed so that there is no 2-block height gaps within the vicinity of the plot
**Result**: program behaves as expected, no need for adjustment

**Test 2**: Terraforming without plots
**Description**: calling terraform without any plots (plots the vector is declared but empty) and terraform is directly called (ignoring exhisting error handling such as the conditional statement and the for loop)
**Setup**: {x = 300, z = -400, village_size = 100} {world seed = 1, test mode = 0}
**Expected Output**: terraform will not do anything but also not crash
**Result**: program crashes with segmentation fault
**Remedy** Terraform method now calls for vector of plots, that way even when method is called directly if 0 plots, it will simply skip and not crash

**Test 3**: Terraforming with plot at lowest possible depth
**Description**: test terraform using a plot with values near Minecraft’s hard min Y (-64)
**Setup**: define a plot where origin and bound are near y = -64
**Expected Output**: platform still generates correctly, does not crash due to Y underflow
**Result**: terraform executes successfully, no crash

## Component 3 - place_wall()

**Test 1**: place wall
**Description**: calling place wall to ensure it places walls around the village that cannot be climbed over
**Setup**: {village_size = 100} {world seed = 1, test mode = 0}
**Expected Output**: wall will be placed arround village and will be impossible to jump over
**Result**: method behaves as expected for any x and z values

## Component 4 - add_waypoints()

**Test 1**: 2 adjacent plots
**Description**: call add_waypoints with 2 adjacent plots
**Setup**: Two plots adjacent
**Expected Output**: returns waypoint of with coordinates equal to the average of both plots
**Result**: method behaves as expected

**Test 2: Three plots spaced very far apart
**Description: ensure add_waypoints still returns waypoints even when plots are far apart
**Setup: define 3 Plot objects 100+ of blocks apart
**Expected Output: returns one waypoint with the average location of all three plots
**Result: waypoint returned correctly, logic behaves as expected

**Test 3**: More than three plots
**Description**: test grouping behavior when 6 plots are passed to add_waypoints
**Setup**: define 6 plots spaced in such a way that grouping behavior triggers
**Expected Output**: two waypoints are returned (one for each group of 3)
**Result**: two valid waypoints returned

**Test 4**: Single plot
**Description**: ensure waypoint generation works with the minimum valid case
**Setup**: pass vector containing only one plot
**Expected Output**: returns waypoint equal to that plot’s coordinates
**Result**: Method behaves as expected

# Task B:
## Component 1 - Room subdivision
**Test 1**: Correct Subdivision
**Description**: Ensure that rooms subdivide properly and none overlap each other
**Setup**: a single plot is passed
**Expected Output**: Rooms subdivide properly without overlapping
**Result**: Works as expected 
**Result**: Passed. Works as expected

## Component 2 - Door placement

**Test 1**: Correct door placement
**Description**: Ensure that each wall only has 1 door
**Setup**: a single plot is passed
**Expected Output**: A wall only contains one door, and no doors are out of bounds
**Remedy (if Applicable)**: Failed. Make sure each room chooses the correct bounds.

**Test 2**: Correct door rotation
**Description**: Ensure that each door is rotated correctly
**Setup**: a single plot is passed
**Expected Output**: All doors are rotated properly
**Result**: Doors aren't rotated
**Remedy (if Applicable)**: Failed. Apply the code to rotate doors.

**Test 3**: All rooms have an exit
**Description**: Ensure all rooms have an exit/
**Setup**: a single plot is passed
**Expected Output**: All rooms have an exit
**Result**: 2 rooms don't have an exit
**Remedy (if Applicable)**: Failed. Make sure each room chooses the correct bounds.

## Component 3 - Furniture placement

**Test 1**: Correct furniture placement
**Description**: Ensure that no furniture overlap with each other, doors or walls.
**Setup**: a single plot is passed
**Expected Output**: No furniture overlaps.
**Result**: Passed. no furnitures overlap.

**Test 2**: Wall furniture correct rotation.
**Description**: Ensure that furniture tied to a wall are rotated correctly.
**Setup**: a single plot is passed
**Expected Output**: All furniture is rotated correctly.
**Result**: Passed. Passed. All furniture rotates correctly.


# Task C:

## Component 1 - Waypoint Connection

**Test 1**: Validating Waypoints' Location
**Description**: Testing use case of Task C where waypoints are not in the bounds of their plot.
**Setup**: loc=10,10 village-size=50, waypoint at coord 70,y,70 plot-border=10, seed=1, testmode
**Expected Output**: Program wont output or connect any way points as waypoints aren't all valid.
**Result**: Passed. Output was the expected output.
**Remedy (if Applicable)**: N/A

**Test 2**: Connection Determing When There is 1 waypoint
**Description**: Testing use case where there is only 1 waypoint and hence no connections can be established.
**Setup**: Singular hardcoded waypoint coordinate or village size small enough to only generate one waypoint (i.e. village size=100 or 50)
**Expected Output**: Program does not create any connectedNodes objects, does not output any connecion info and also continues as normal.
**Result** Passed. Output was the expected output.
**Remedy (if Applicable)**: N/A 

**Test 3**: Connection Determing When There is no waypoints
**Description**: Testing use case where there is no waypoints to see how program handles empty data.
**Setup**: Empty waypoint vector, caused by position of village resulting in no valid waypoint locations.
**Expected Output**: Program runs and exits normally, just not creating any connections.
**Result** Failed. Program execution results in a segmentation fault once empty vector is parsed into the create connections method.
**Remedy (if Applicable)**: Add if statement to start of create waypoint connections method to prevent code from running if the parsed waypoint vector is empty.

## Component 2 - House to Waypoint Connection

**Test 1**: Standard Test for House to Waypoint
**Description**: Basic Test Case to see how house to waypoint connection works for usual scenarios
**Setup**: loc_x = 327, loc_z = 333, village_size = 100 plot_border = 10, seed = 0, testmode on  
**Expected Output**: Program prints connections from waypoint to house and creates path accordingly.
**Result**: Failed. No connections were created, hence nothing was outputted and no paths were made. 
**Remedy (if Applicable)**: Create seperarte function for waypoint to house connection to allow for multiple house to connect to one waypoint

**Test 2**: 1 Waypoint and 2 Houses
**Description**: Test case to see program's behaviour where there is 2 houses and 1 waypoint
**Setup**: loc_x = 327, loc_z = 333, village_size = 100 plot_border = 10, seed = 0, testmode on  
**Expected Output**: Program correctly connects houses to waypoint
**Result**: Passed. Output is expected output.
**Remedy (if Applicable)**: N/A

**Test 3**: 2 Waypoints and 3 Houses
**Description**: Test case to see program's behaviour where there is 3 houses and 2 waypoints
**Setup**: loc_x = 327, loc_z = 333, village_size = 200 plot_border = 10, seed = 0, testmode on  
**Expected Output**: Program correctly connects houses to the closest waypoint
**Result**: Passed. Output is expected output.
**Remedy (if Applicable)**: N/A

## Component 3 - Path Creation

**Test 1**: Creating Path in a Realistic Plot Size
**Description**: Testing path creation with distances realistic to actual use (waypoints positioned over a possible village size).
**Setup**: loc_x = 192, loc_z = 129, village_size = 100 plot_border = 10, seed = 0, testmode on
**Expected Output**: Program correctly creates connection and runs through bfs to create the path.
Determining Connections...
(157,70,139) (177,72,123)
(177,72,123) (193,63,100)
Creating Paths...
Path to (157,70,139) to (177,72,123)
Frontier: (157,70,139)
Frontier: (158,70,138)
Frontier: (159,70,137)
Frontier: (160,70,136)
Frontier: (161,70,135)
Frontier: (162,70,134)
Frontier: (163,70,133)
Frontier: (164,71,132)
Frontier: (165,71,131)
Frontier: (166,71,130)
Frontier: (167,71,129)
Frontier: (168,72,128)
Frontier: (169,72,127)
Frontier: (170,72,126)
Frontier: (171,72,125)
Frontier: (172,72,124)
Frontier: (173,72,123)
Frontier: (174,72,123)
Frontier: (175,72,123)
Frontier: (176,72,123)
Frontier: (177,72,123)
Path Created!
Path to (177,72,123) to (193,63,100)
Frontier: (177,72,123)
Frontier: (178,72,122)
Frontier: (179,72,121)
Frontier: (180,72,120)
Frontier: (181,72,119)
Frontier: (182,72,118)
Frontier: (183,72,117)
Frontier: (184,72,116)
Frontier: (185,72,115)
Frontier: (186,71,114)
Frontier: (187,70,113)
Frontier: (188,69,112)
Frontier: (189,68,111)
Frontier: (190,67,110)
Frontier: (191,66,109)
Frontier: (192,65,108)
Frontier: (193,64,107)
Frontier: (193,63,106)
Frontier: (193,63,105)
Frontier: (193,63,104)
Frontier: (193,63,103)
Frontier: (193,63,102)
Frontier: (193,63,101)
Frontier: (193,63,100)
Path Created!
**Result**: Passed. Output was the expected output.
**Remedy (if Applicable)**: N/A

**Test 2**: Path Creation Where There is No Walkable Path
**Description**: Seeing if a path is created even if there is no walkable path (height increases >2, obstructions present, etc.).
**Setup**: Hardcoded coordinates to connect to and one is fully obstructed by 2 block high walls, seed = 0, testmode on
**Expected Output**: Path is not created/"Can't Create Path! (no possible path)" is outputted and program continues as usual.
**Result**: Failed. Program builds unwalkable path over 2 block high walls.
**Remedy (if Applicable)**: Added additional checks in pathfinding to skip coordinates where height needs to be increased by more than 2.

**Test 3**: Path Creation When There is No Waypoints 
**Description**: Testing use case where there is no waypoints (and hence no connections that need paths created) to check if program handles case properly and exits naturally
**Setup**: Empty waypoint vector, caused by position of village resulting in no valid waypoint locations.
**Expected Output**: Program runs and exits normally, not creating any paths
**Result** Passed (due to additions from waypoint connection test 3). Output is the expected output. 
**Remedy (if Applicable)**: N/A

## Component 4 - Building Waypoint Structures

**Test 1**: Building Structures in normal use (with task a)
**Description**: Standard test case for waypoint structure generation, checks if generation works properly with task a.
**Setup**: loc_x = 338, loc_z = 187, village_size = 200, plot_border = 10, seed = 0, testmode on
**Expected Output**: Structures are built and placed in waypoints generated by task a.
**Result**: Passed. Ouput was the expected output.
**Remedy (if Applicable)**: N/A

**Test 3**: Structure Generation When There is No Waypoints 
**Description**: Testing use case to see how program reacts when it does not have any waypoints to generate structures on.
**Setup**: Empty waypoint vector, caused by position of village resulting in no valid waypoint locations.
**Expected Output**: Program runs and exits normally, not generating any structures
**Result** Passed. Output is the expected output. 
**Remedy (if Applicable)**: N/A

# Example Test:
## Task B Subdividing Building:
**Test 1**: Normal Usage:
**Description**: Testing a normal use case for recursive subdivision.
**Setup**: loc=123,123 village-size=50, plot-border=10, seed=1, testmode
(123,123) should be within superflat terrain, to ensure no environmental disruptions.
**Expected output**
XXXXXXXXXXXXXXXXXXXXX
X    X    X    X    X
X    .    .    .    X
X    X    X    X    X
X    X    X    X    X
XXX.XXXX.XXXX.XXXX.XX
X    X    X    X    X
X    X    X    X    X
X    X    X    X    X
X    X    X    X    X
XXX.XXXX.XXXX.XXXX.XX
X    X    X    X    X
X    X    X    X    X
X    X    X    X    X
X    X    X    X    X
XXX.XXXX.XXXX.XXXX.XX
X    X    X    X    X
X    .    .    .    X
X    X    X    X    X
X    X    X    X    X
XXXXXXXXXXXXXXXXXXXXX
