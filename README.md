# MMORPG-Style Game Server

This game server, inspired by the [Rusty Lake games](https://www.rustylake.com), is a multithreaded server written in C++. It supports a text-based MMORPG-style game and is responsible for handling the game logic and player interactions. This server follows the Lurk protocol for server-client communication, which was developed by Dr. Seth Long. 

Once connected to the server, players create a character and begin the game. Then they can explore rooms, fight enemies, loot characters, and send messages to other players. 

![A screenshot of the game server in the LurkLake client](https://github.com/AterMathematica/Lurk_Game_Server/blob/main/Documentation/client_functionality_2.png)
*Pictured: The game server connected to the accompanying LurkLake game client.*

The accompanying game client, LurkLake (pictured above) can be found in this [GitHub repository](https://github.com/AterMathematica/Lurk_Game_Client). Since this server implements the Lurk protocol communication, it is compatible with any game client that uses the Lurk protocol. 

## Features
-	**Multithreading:** The server uses multithreading to support concurrent client processing.
-	**Player interaction:** Connected players can interact with each other through the shared game environment and in-game messages.
-	**Character Creation:** Before starting the game, players create their characters by distributing 1,860 points among attack, defense and regeneration attributes. 
-	**Exploration:** Players can move between connected rooms to explore the game map. 
-	**Combat & Looting:** Players can fight enemies and loot them once defeated.

## File Structure
-	**lurkserv_anestasha.cpp** is the server program which handles client connections and server-side game logic
- **map.cpp** defines the server’s map, including information about the rooms, room connections and the enemies present in each room.
-	**lurk_structs.h** defines the structures used to represent Lurk protocol messages 
-	**runlurk_anestasha** is a shell script that launches and monitors the server. It appends timestamped server output to a log file and will restart the server 2 minutes after a crash.

## Server Architecture
The following diagram describes the server’s execution flow, beginning with an incoming client connection and the creation of the client thread. The subsequent logic is handled within that client thread. 

A key is provided in the image to improve readability. A PDF version of this diagram is also available [here](https://github.com/AterMathematica/Lurk_Game_Server/blob/main/Documentation/LURK_Server_Logic.pdf). 

![A diagram that describes the server’s execution flow, beginning with an incoming client connection and the creation of the client thread.](https://github.com/AterMathematica/Lurk_Game_Server/blob/main/Documentation/LURK_Server_Logic.png)

## Testing & Performance
Server performance and capacity were evaluated using a testing script provided by Dr. Seth Long. The script included arguments for configurable bot loads and bot actions, to simulate varying levels of user activity. These tests were used to evaluate server behavior under different workloads and discover opportunities for optimization.

## More on the Lurk Protocol
The protocol consists of 14 message types that define server-client communication. Each message type represents a specific action or exchange of information between the server and client. The server is responsible for processing game logic, combat results and looting. The client handles server communication and player interaction. 

**Message Types:**
-	**MESSAGE:** Sends messages to other players.
-	**CHANGEROOM:** Used by the client to move to a different room.
- **FIGHT:** Initiates a fight against any monsters in the room.
-	**PVPFIGHT:** Initiates a fight against another chosen player (this option is unavailable for this server).
-	**LOOT:** Used to loot gold from a dead player or monster.
-	**START:** Initiates the game.
-	**ERROR:** Notifies the client of an error.
-	**ACCEPT:** Acknowledges a successful action that requires no additional response.
-	**ROOM:** Sent by the server to describe the room that the player is in. 
- **CHARACTER:** Describes players, monsters and other entities. 
-	**GAME:** Provides information about the game. 
-	**LEAVE:** Used by the client to leave the game. 
-	**CONNECTION:** Describes the rooms connected to the current room.
-	**VERSION:** Communicates the server version upon initial connection..

**This protocol was written by Dr. Seth Long. More in-depth protocol information can be found in [this PDF](https://github.com/AterMathematica/Lurk_Game_Server/blob/main/Documentation/LURK_Protocol.pdf).**
