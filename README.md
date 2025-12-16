Description:
A C++ program that simulates a social network backend using Graphs for friendships and AVL Trees for user posts, supporting commands to manage users, friendships, and posts.

Features:

username and post contents are not case sensitive. Like, If you input your username "AbcD", then my program will recognize it as "abcd".

ADD_USER <username>:
1) create a new vertex in the graph.
2) I'm handling trailing and leading spaces 
  for eg, {ADD_USER <username>} and {ADD_USER     <username> } will be considered as same.     


ADD_FRIEND <username1> <username> :
1) connect both the users through an edge in the graph.
2) handles all the edge cases 
3) I'm handling trailing and leading spaces, just like that in the ADD_USER feature


LIST_FRIENDS <username> :
1) list all the neighbours of the user in the graph
2) handles all the edge cases 
3) Prints an alphabetically sorted list of the specified username’s friends.
4) I'm handling trailing and leading spaces, just like that in the ADD_USER feature


SUGGEST_FRIENDS <username> <N>:
1) Recommends up to N new friends who are neighbours of neighbours but not already friends.
2) Recommendations are ranked by the number of mutual friends 
3) Ties are broken by alphabetical order of usernames.
4) If N is 0, output nothing. 
5) If fewer than N candidates exist, list all available.
6) handles negative N cases and leading/trailing spaces.


DEGREES_OF_SEPARATION <username1> <username2>:
1)  Calculates the length of the shortest path of friendships between two usernames. 
2) If no path exists, return -1.
3) I'm handling trailing and leading spaces, just like that in the ADD_FRIEND feature


ADD_POST <username> "<post content>":
1)  Add a post whose content is the post_content string, to the posts created by the specified user
2) post_content must be inside the quotes


OUTPUT_POSTS <username> <N>:
1) Output the most recent N posts of the user, in reverse chronological
 order. 
2) If N is -1, you should output all the posts by the user. 
3) If there are fewer than N posts by the user, then list all available posts.
4) extra space handling is there as well
