# Zappy AI Client

This documentation provides a comprehensive guide to the AI client's commands, connection protocol, and interaction with the Zappy server, facilitating the development and testing of AI behaviors in the Zappy world.

An AI client designed to interact with the Zappy server, executing various commands to simulate actions and behaviors in the Zappy world.

## AI Protocol

Each AI client can perform a set of predefined actions, receiving responses from the server as specified. The following table details the available actions, their corresponding commands, time limits, and expected responses:

|            Action            |       Command      | Time limit |                 Response                 |
|:----------------------------:|:------------------:|:----------:|:----------------------------------------:|
|       Move up one tile       |     __Forward__    |     7/f    |                    ok                    |
|        Turn 90° right        |      __Right__     |     7/f    |                    ok                    |
|         Turn 90° left        |      __Left__      |     7/f    |                    ok                    |
|          Look around         |      __Look__      |     7/f    |            [tile1, tile2,...]            |
|           Inventory          |    __Inventory__   |     1/f    |        [linemate n, sibur n, ...]        |
|        Broadcast text        | __Broadcast text__ |     7/f    |                    ok                    |
|  Number of team unused slots |   __Connect_nbr__  |      -     |                   value                  |
|         Fork a player        |      __Fork__      |    42/f    |                    ok                    |
| Eject players from this tile |      __Eject__     |     7/f    |                   ok/ko                  |
|       Death of a player      |         _-_        |      -     |                   dead                   |
|          Take object         |   __Take object__  |     7/f    |                   ok/ko                  |
|        Set object down       |   __Set object__   |     7/f    |                   ok/ko                  |
|       Start incantation      |   __Incantation__  |    300/f   | Elevation underway | Current level: k/ko |

- **Note:** In case of a bad/unknown command, the server will respond with "ko".

## Connection Protocol

### Initial Connection

The AI client's connection to the server follows these steps:

1. **Open a socket** on the server’s port.
2. **Server sends:** `WELCOME\n`
3. **Client responds:** `TEAM-NAME\n`
4. **Server sends game information** (details of the world dimensions and available slots).

- **X and Y**: World’s dimensions.
- **CLIENT-NUM**: Number of available slots for the team.

### Command Execution

- The client can send up to 10 requests without receiving a response. Any more than 10, and the server will drop incoming commands.
- Commands are executed in the order they are received.
- Execution time for actions is calculated using the formula: `action / f`, where `f` is the reciprocal of the time unit. By default, `f=100`.

## Incantations

### Requirements

To initiate an incantation, the following must be gathered on the same tile:
- A certain number of each required stone.
- A certain number of players at the same level.

### Process

1. A player initiates the incantation.
2. The server checks if all requirements are met:
   - If not, the player receives `ko` immediately.
3. If requirements are met, the incantation begins:
   - Participants cannot perform other actions until the incantation is complete.
   - At the end of the incantation, required resources are consumed, and all participants advance to the next level.

## Example Usage

### Basic Commands

```
# Move forward
Forward

# Turn right
Right

# Turn left
Left

# Look around
Look

# Check inventory
Inventory

# Broadcast a message
Broadcast Hello world

# Check the number of unused slots for the team
Connect_nbr

# Fork a new player
Fork

# Eject players from the current tile
Eject

# Take an object (e.g., food)
Take food

# Set down an object (e.g., linemate)
Set linemate

# Start an incantation
Incantation
```

### Connection Example

```
# Open a socket to the server's port
telnet localhost <port>

# Server response
WELCOME

# Client sends team name
MyTeamName

# Server sends game information
X Y CLIENT-NUM
```
