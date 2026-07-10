#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/ip.h>
#include<arpa/inet.h>
#include<stdio.h>
#include<unistd.h>
#include<signal.h>
#include<iostream>
#include<vector>
#include<thread>
#include<string.h>
#include "map.cpp"

using namespace std;

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                    Server Details                   %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/

uint16_t testing = 1;
uint16_t testing_port = 5048;
uint16_t persisent_port = 5046;

const char *test_desc = "Anestasha's Lurk Server testing description.";
uint16_t test_desc_len = 45;

const char *description = "After arriving at the Rusty Lake Mental Health & Fishing facility and relishing a delicious home-cooked meal, you retire to your suite's lavish bed. When you awake, you find yourself lying on the dimly lit forest floor, confused and disoriented. Struggling to make sense of your surroundings, you stumble onto your feet and begin looking around with weary eyes. And so begins your expedition at\n\n"
"\t\t\t'||'''|,                  ||                '||             '||            \n"
"\t\t\t ||   ||                  ||                 ||              ||            \n"
"\t\t\t ||...|' '||  ||` ('''' ''||''  '||  ||`     ||      '''|.   || //`  .|''|,\n"
"\t\t\t || \\     ||  ||   `'')   ||     `|..||      ||     .|''||   ||<<    ||..||\n"
"\t\t\t.||  \\\\   `|..'|. `...'   `|..'      ||     .||...| `|..||. .|| \\\\   `|... \n"
"\t\t\t                                  ,  |'                                    \n"
"\t\t\t                                   ''                                     \n";

uint16_t description_len = 949;

struct version lurkver_anestasha = {
	.type = 14,
	.major = 2,
	.minor = 3,
	.ext_len = 0
};

struct game lurk_anestasha = {
	.type = 11,
	.init_pts = 1860,
	.stat_lim = 42296,
	//Use test description if we are in testing mode
	.desc_len = (testing == 0) ? description_len : test_desc_len, 
	.desc = (testing == 0) ? description : test_desc
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%           Client Shared Resource Control            %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/

pthread_mutex_t client_mutex = PTHREAD_MUTEX_INITIALIZER;
vector<struct client_character *> client_characters;
vector<struct client_player *> clients;

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                 Sending Functions                     %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/

int send_error(int fd, char *mesg, uint8_t c){
    char *err_mesg = mesg;
    uint16_t err_mesg_len = strlen(err_mesg);
    struct error err = {
        .type = 7,
        .code = c,
        .mesg_len = err_mesg_len,
        .mesg = err_mesg
    };

    if(write(fd, &err, 4) != 4){
        printf("Client %d: Error in sending error header\n", fd);
        return 1;
    }else{
        if(write(fd, err.mesg, err.mesg_len) != err.mesg_len){
            printf("Client %d: Error in sending error description\n", fd);
            return 1;
        }
    }
    return 0;
}

int send_accept(int fd, uint8_t tp){
	struct accept acpt = {
		.type = 8,
		.accept_type = tp
	};

	if(write(fd, &acpt, 2) != 2){
		printf("Client %d: Error in sending accept for type %d\n", fd, tp);
		return 1;
	}

	return 0;
}

int send_narration(int fd, char *mesg, char *client_char_name){

	uint16_t len = strlen(mesg);
	uint16_t name_len = strlen(client_char_name);

	struct narration_message narr_mesg;
	narr_mesg.type = 1;
	narr_mesg.mesg_len = len;
	strncpy(narr_mesg.rec_name, client_char_name, name_len);
	strncpy(narr_mesg.send_name, "Mr. Owl", 8);
	narr_mesg.narr_mark[0] = 0;
	narr_mesg.narr_mark[1] = 1;
	narr_mesg.mesg = mesg;


	//Send message header
	if(write(fd, &narr_mesg, 67) != 67){
		printf("Client %d: Error in sending message header\n", fd);
		return 1;
	}

	//Send message contents
	if(write(fd, narr_mesg.mesg, narr_mesg.mesg_len) != narr_mesg.mesg_len){
		printf("Client %d: Error in sending narration message contents\n", fd);
		return 1;
	}

	return 0;
}

int send_connections(int fd, int rm_num){
	const struct room rm = rooms[rm_num - 1];
    for(size_t i = 0; i < rm.num_connect; i++){
        const auto &rm_cnct = rm.connections[i];
        if(write(fd, &rm_cnct, 37) != 37){
            printf("Client %d:Error in sending connection header package\n", fd);
            return 1;
        }else{
            if(write(fd, rm_cnct.desc, rm_cnct.desc_len) != rm_cnct.desc_len){
                printf("Client %d: Error in sending connection description\n", fd);
                return 1;
            }
        }
    }
	return 0;
}

int send_room_and_entity(int fd, int rm_num){
	//Find room using the room number given
	struct room rm = rooms[rm_num - 1];
	//Send the room
	if(write(fd, &rm, 37) != 37){
		printf("Client %d: Error in sending room header\n", fd);
		return 1;
	}else{
		if(write(fd, rm.desc, rm.desc_len) != rm.desc_len){
			printf("Client %d: Error in sending room description\n", fd);
			return 1;
		}
	}
	//Send the entity in that room

	if(write(fd, &rm.en, 48) != 48){
		printf("Client %d: Error in sending entity header\n", fd);
		return 1;
	}else{
		if(write(fd, rm.en.desc, rm.en.desc_len) != rm.en.desc_len){
			printf("Client %d: Error in sending entity description\n", fd);
			return 1;
		}
	}
	return 0;
}

int send_client_player(int fd, struct client_character *cc){
	//Send type (client_character struct has no type member)
	uint8_t type = 10;
	if(write(fd, &type, 1) != 1){
		printf("Client %d: Error in sending client character type\n", fd);
		return 1;
	}
	if(write(fd, cc, 47) != 47){
		printf("Client %d: Error in sending client character header\n", fd);
		return 1;
	}else{
		if(write(fd, cc->desc, cc->desc_len) != cc->desc_len){
			printf("Client %d: Error in sending client character description\n", fd);	
			return 1;
		}
	}
	return 0;
}

int send_sever_character(int fd, struct server_character *sc){
	if(write(fd, sc, 48) != 48){
		printf("Client %d: Error in sending server character header\n", fd);
		return 1;
	}else{
		if(write(fd, sc->desc, sc->desc_len) != sc->desc_len){
			printf("Client %d: Error in sending server character description\n", fd);
			return 1;
		}
	}
	return 0;
}

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                   Clean-up Functions                  %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
int fuzz_count = 0;

int check_name(char *name, int len){
    for(int i = 0; i < len; i++){
        if(!isalnum(name[i])){ //false - suspected fuzz
            return 1;
        }
    }
    return 0;
}

int remove_client_char(int fd, char *nm){
	//Remove the requested character (and associated player) from the global vector
	bool found_char = 0;
	bool found_client = 0;
	bool found = found_char && found_client;
	int res = pthread_mutex_lock(&client_mutex);
	if(res){
		printf("Client %d: Could not aquire mutex\n", fd);
		return 1;
	}

	//Remove character
	for(int i = 0; i < client_characters.size(); i++){
		if(!strcmp(client_characters[i]->name, nm)){ //This is the client character to remove
			found_char = 1;
			client_characters[i] = client_characters[client_characters.size() - 1]; //overwrite char with char from end of vector (to remove)
			client_characters.pop_back(); //remove the end item, now a duplicate
			printf("Client %d: Removed character with name %s from global client_characters vector\n", fd, nm);
		}
	}
	//Remove player associated with character
	for(int i = 0; i < clients.size(); i++){
		// printf("Client %d: Player with name %s has fd %d\n", fd, clients[i]->name, clients[i]->fd);
		if(!strcmp(clients[i]->name, nm)){ //This is the client player to remove
			found_client = 1;
			clients[i] = clients[clients.size() - 1]; //overwrite player with player from end of vector (to remove)
			clients.pop_back();
			printf("Client %d: Removed player with name %s from global clients vector\n", fd, nm);
		}
	}

	res = pthread_mutex_unlock(&client_mutex);
	if(res){
		printf("Client %d: Could not unlock mutex\n", fd);
		return 1;
	}

	if(!(found_char && found_client)){
		printf("Client %d: Requested character (with name %s) could not be found in the global client_characters vector\n", fd, nm);
		return 1;
	}else{
		return 0;
	}
		
}

/*Used to check character names before acceptance. 
	- mainly to help reduce the number of fuzz characters that make it through 
		- this is why every name we iterate over, we only */
// int name_acceptable(int fd, char *name){

// 	return 0;
// }

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                Client Thread Function               %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
void client_thread(int fd){
	printf("Client %d: Starting client thread\n", fd);

	//Create a character struct instance for the client
    struct client_character *client_char = (struct client_character *)malloc(48);
	//Create a client_player struct instance (fd is attatched here)
	struct client_player *client = (struct client_player*)malloc(36);
	//Create a client_message struct instance for our use
	uint16_t mesg_buffer_bytes = 0;
 	struct client_message *client_mesg = (struct client_message *)malloc(74);

	bool bool_client_char;
	bool bool_client_char_desc = 0;
	bool bool_client;
	bool bool_client_mesg;
	bool bool_client_mesg_mesg = 0;

	if(!client_char)
		bool_client_char = 0;
	else{
		bool_client_char = 1;
		strncpy(client_char->name, "uninit", 7);
		client_char->flags = static_cast<uint8_t>(~(ALIVE | JOIN_BATTLE | MONSTER | STARTED | READY));
		client_char->attack = 0;
		client_char->defense = 0;
		client_char->regen = 0;
		client_char->health = 0;
		client_char->gold = 0;
		client_char->curr_room = 0;
		client_char->desc_len = 0;
	}
	if(!client)
		bool_client = 0;
	else{
		bool_client = 1;
		strncpy(client->name, "uninit", 7);
		client->curr_room = 0;
		client->fd = -1;
	}
	if(!client_mesg)
		bool_client_mesg = 0;
	else{
		bool_client_mesg = 1;

		client_mesg->mesg_len = 0;
		strncpy(client_mesg->rec_name, "uninit", 7);
		strncpy(client_mesg->send_name, "uninit", 7);
	}

	if(!(bool_client && bool_client_char && bool_client_mesg)){ //One of them failed, free successful ones and close client connection
		if(!bool_client_char){ //character failed
			if(!bool_client){ //player failed
				if(!bool_client_mesg){ //message failed
					printf("Client %d: Failed to allocate buffers\n", fd);
					goto close_clientfd; //All allocation failed, no need to free, just close
				}
				else{ //character and player failed, client_mesg was allocated
					printf("Client %d: Failed to allocate character and player\n", fd);
					free(client_mesg); //free that space 
					bool_client_mesg = 0;
					goto close_clientfd; //close connection
				}
			}else{ //character failed, player successful
				if(!bool_client_mesg){ //client_mesg failed
					printf("Client %d: Failed to allocate character and message buffers\n", fd);
					free(client);
					bool_client = 0;
					goto close_clientfd;
				}else{ //character failed - player, client_msg successful
					printf("Client %d: Failed to allocate character buffer\n", fd);
					free(client);
					bool_client = 0;
					free(client_mesg);
					bool_client_mesg = 0;
					goto close_clientfd;
				}

			}

		}else{ //character successful
			if(!bool_client){ // player failed
				if(!bool_client_mesg){ //message failed
						printf("Client %d: Failed to allocate player and message buffers\n", fd);
						free(client_char); //character was the only successful allocation
						bool_client_char = 0;
						goto close_clientfd;
				}else{//character and message contents succeeded
						printf("Client %d: Failed to allocate player buffer\n", fd);
						free(client_char);
						bool_client_char = 0;
						free(client_mesg->mesg);
						goto close_clientfd;
				}
			}else{ //character successful, player successful
				if(!bool_client_mesg){ //message failed 
						printf("Client %d: Failed to allocate message buffer\n", fd);
						free(client_char);
						bool_client_char = 0;
						free(client);
						bool_client = 0;
						goto close_clientfd;					
				}// there should be no else, the else would be all were successful, if they were we wouldn't be in this loop
			}
		}

	}//else all allocation was successful


	//Initial packets - sent once connected
	//Send the version
	if(write(fd, &lurkver_anestasha, 5) != 5){
		printf("Client %d: Error in sending version\n", fd);
		goto remove_free_and_close;
	}
	//Send the game header
	if(write(fd, &lurk_anestasha, 7) != 7){
		printf("Client %d: Error in sending game\n", fd);
		goto remove_free_and_close;
	}else{
		//Send the game description
		if(write(fd, lurk_anestasha.desc, lurk_anestasha.desc_len) != lurk_anestasha.desc_len){
			printf("Client %d: Error in sending game description\n", fd);
			goto remove_free_and_close;
		}
	}
	
	//Begin handing client interactions
	while(1){
		uint8_t type;
		int fnct_res;
		int mutex_res;
		size_t readlen;
again:
		readlen = read(fd, &type, 1);
		if(readlen < 1){
			printf("Client %d: readlen = %d, removing client\n", fd, readlen);

			//Close
			goto remove_free_and_close;
		}
		
		// printf("Client %d: Sent type %hhu\n", fd, type);

		//[MESSAGE], [CHANGEROOM], [FIGHT], [PVPFIGHT], [LOOT]
		if(type == 1 || type == 2 || type == 3 || type == 4 || type == 5){
			//All of these types require the player to have started (check STARTED flag)
			if(!(client_char->flags & STARTED)){ //client character ~STARTED
				//Create and send error package
				fnct_res = send_error(fd, (char *)"Cannot perform this action without starting the game.", 5);
				if(fnct_res)
					goto remove_free_and_close;
				goto again;
			}
			/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
			%%                 [MESSAGE] Type 1                    %%
			%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
			if(type == 1){
				printf("Client %d: Sending a message\n", fd);
				//Read message header
				if(recv(fd, client_mesg, 66, MSG_WAITALL) != 66){
					printf("Client %d: Error in reading message header\n", fd);
					
					//Reset message buffer
					client_mesg->mesg_len = 0;
					strncpy(client_mesg->rec_name, "uninit", 7);
					strncpy(client_mesg->send_name, "uninit", 7);

					goto remove_free_and_close;
				}

				printf("Client %d: Received message\n", fd);
				printf("Client %d: \tRecipient name: %s\n", fd, client_mesg->rec_name);
				printf("Client %d: \tSender name: %s\n", fd, client_mesg->send_name);
				printf("Client %d: \tMessage length: %d\n", fd, client_mesg->mesg_len);

				//Allocate space for message
				if(!bool_client_mesg_mesg){
					client_mesg->mesg = (char *)malloc(client_mesg->mesg_len + 1);
					if(!client_mesg->mesg)
						printf("Client %d: Failed to allocate space for message contents\n", fd);
					client_mesg->mesg[client_mesg->mesg_len] = 0;
					mesg_buffer_bytes = client_mesg->mesg_len + 1;
					bool_client_mesg_mesg = 1;
				}
				else{
					printf("Client %d: Something went wrong\n", fd);
				}

				//Read message
				if(recv(fd, client_mesg->mesg, client_mesg->mesg_len, MSG_WAITALL) != client_mesg->mesg_len){
					printf("Client %d: Error in receiving message contents", fd);

					//Reset message buffer
					client_mesg->mesg_len = 0;
					strncpy(client_mesg->rec_name, "uninit", 7);
					strncpy(client_mesg->send_name, "uninit", 7);

					goto remove_free_and_close;
				}

				//Set narration marker
				client_mesg->name_end[1] = 0;

				//Send to target
				bool target_found = 0;
				mutex_res = pthread_mutex_lock(&client_mutex);
				if(mutex_res){
					printf("Client %d: Could not aquire mutex\n", fd);
				}

				for(struct client_player *player : clients){
					if(!strcmp(client_mesg->rec_name, player->name)){ //this is the recipient
						target_found = 1;
						//Send message type
						uint8_t send_type = 1;
						if(write(player->fd, &send_type, 1) != 1){
							printf("Client %d: Error in sending message type to recipient\n", fd);

							send_error(fd, (char *)"Message could not be sent to recipient.", 0); //not keeping track of result because if there is an error we are headed to the close statement, so no need to behave differently 

							//Reset message buffer
							client_mesg->mesg_len = 0;
							strncpy(client_mesg->rec_name, "uninit", 7);
							strncpy(client_mesg->send_name, "uninit", 7);

							//Unlock mutex
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res){
								printf("Client %d: Failed to unlock mutex\n", fd);
								goto remove_free_and_close;
							}

							goto again;
						}

						//Send message header
						if(write(player->fd, client_mesg, 66) != 66){
							printf("Client %d: Error in sending message header to recipient\n", fd);

							send_error(fd, (char *)"Message could not be sent to recipient.", 0); //not keeping track of result because if there is an error we are headed to the close statement, so no need to behave differently 

							//Reset message buffer
							client_mesg->mesg_len = 0;
							strncpy(client_mesg->rec_name, "uninit", 7);
							strncpy(client_mesg->send_name, "uninit", 7);

							//Unlock mutex
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res){
								printf("Client %d: Failed to unlock mutex\n", fd);
								goto remove_free_and_close;
							}

							goto again;
						}

						//Send message contents
						if(write(player->fd, client_mesg->mesg, client_mesg->mesg_len) != client_mesg->mesg_len){
							printf("Client %d: Error in sending message contents to recipient\n", fd);

							send_error(fd, (char *)"Message could not be sent to recipient.", 0); //not keeping track of result because if there is an error we are headed to the close statement, so no need to behave differently 

							//Reset message buffer
							client_mesg->mesg_len = 0;
							strncpy(client_mesg->rec_name, "uninit", 7);
							strncpy(client_mesg->send_name, "uninit", 7);

							//Unlock mutex
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res){
								printf("Client %d: Failed to unlock mutex\n", fd);
								goto remove_free_and_close;
							}

							goto again;
						}
					}
				}

				mutex_res = pthread_mutex_unlock(&client_mutex);
				if(mutex_res){
					printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				//Accept
				uint8_t accept_type = 1;
				send_accept(fd, accept_type);

				//Reset message buffer
				client_mesg->mesg_len = 0;
				strncpy(client_mesg->rec_name, "uninit", 7);
				strncpy(client_mesg->send_name, "uninit", 7);

				//deallocate
				printf("Client %d: Attempting to free message contents\n", fd);
				if(bool_client_mesg_mesg){
					free(client_mesg->mesg);
					bool_client_mesg_mesg = 0;
				}

				goto again;
			}
			/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
			%%                 [CHANGEROOM] Type 2                 %%
			%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
			if(type == 2){
				// printf("Client %d: Attemtping to change rooms\n", fd);
				uint16_t rm_dest;
				if(recv(fd, &rm_dest, 2, MSG_WAITALL) != 2){
					printf("Client %d: Error in receiving room desination (CHANGEROOM)\n", fd);
					goto remove_free_and_close;
				}
				/*%%%%%%%%%%%%%%%%%%%%%%% INVALID %%%%%%%%%%%%%%%%%%%%%%% */
				if(rm_dest <= 0 || rm_dest > 11){ //These are invalid room numbers
				// if(rm_dest <= 0 || rm_dest > 2){ //Reduced valid numbers for testing CHANGEROOM functionlaity
					printf("Client %d: Attempted to change to a nonexistent room\n", fd);
					//Send bad room error
					fnct_res = send_error(fd, (char *)"This room does not exist.", 1);
					if(fnct_res)
						goto remove_free_and_close;
					goto again;
				}
				//Is the room connected?
				bool connected = 0;
				struct room client_curr_room = rooms[client_char->curr_room - 1]; //rooms start at 1 not 0
				for(size_t i = 0; i < client_curr_room.num_connect; i++){
					const auto &room = client_curr_room.connections[i];
					if(room.room_num == rm_dest){//It is connected!
						connected = 1;
						break;
					}
				}
				/*%%%%%%%%%%%%%%%%%%%%%%% INVALID %%%%%%%%%%%%%%%%%%%%%%% */
				if(!connected){ //room dest is not connected to current room
					printf("Client %d: Attempted to change to a room that is not connected\n", fd);
					fnct_res = send_error(fd, (char *)"This room is not connected to the current room.", 1);
					if(fnct_res)
						goto remove_free_and_close;
					goto again;
				}
				/*%%%%%%%%%%%%%%%%%%%%%%% PROCEEDING... (VALID) %%%%%%%%%%%%%%%%%%%%%%% */
				//Save old room num
				uint16_t old_rm_num = client_char->curr_room;

				//Remember if we need to send players to the client character
				bool bool_new_rm_players = 0;

				/*%%% CHANGEROOM %%%*/
				client_char->curr_room = rm_dest;
				client->curr_room = rm_dest;

				mutex_res = pthread_mutex_lock(&client_mutex);
				if(mutex_res){
					printf("Client %d: Failed to aquire mutex\n", fd);
					goto remove_free_and_close;
				}

				for(int i = 0; i < clients.size(); i++){
					/*%%% MESSAGE PLAYERS IN OLD ROOM RE: EXIT %%%*/
					if(clients[i]->curr_room == old_rm_num){
						//Send character
						fnct_res = send_client_player(clients[i]->fd, client_char);
						if(fnct_res){
							printf("Client %d: Failed to send character to client %d after CHANGEROOM\n", fd, clients[i]->fd);
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res)
								printf("Client %d: Failed to unlock mutex\n", fd);
							goto remove_free_and_close;
						}

						//Send message
						fnct_res = send_narration(clients[i]->fd, (char *)"A fellow guest has left this area.", clients[i]->name);
						if(fnct_res){
							printf("Client %d: Failed to send message to client %d after CHANGEROOM\n", fd, clients[i]->fd);
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res)
								printf("Client %d: Failed to unlock mutex\n", fd);
							goto remove_free_and_close;
						}
					}
					/*%%% MESSAGE PLAYERS IN CURRENT ROOM RE: ENTRANCE %%%*/
					if(clients[i]->curr_room == client_char->curr_room && clients[i]->fd != fd){
						//Set our boolean
						bool_new_rm_players = 1;

						//Send character
						fnct_res = send_client_player(clients[i]->fd, client_char);
						if(fnct_res){
							printf("Client %d: Failed to send character to client %d after CHANGEROOM\n", fd, clients[i]->fd);
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res)
								printf("Client %d: Failed to unlock mutex\n", fd);
							goto remove_free_and_close;
						}

						//Send message
						fnct_res = send_narration(clients[i]->fd, (char *)"A fellow guest has entered this area.", clients[i]->name);
						if(fnct_res){
							printf("Client %d: Failed to send message to client %d after CHANGEROOM\n", fd, clients[i]->fd);
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res)
								printf("Client %d: Failed to unlock mutex\n", fd);
							goto remove_free_and_close;
						}
					}
					
				}

				/*%%%%%%%%%%%%%%%%%%%%%%% NEW ROOM DETAILS %%%%%%%%%%%%%%%%%%%%%%% */
				//Send current room and entity
				fnct_res = send_room_and_entity(fd, client_char->curr_room);
				if(fnct_res){
					mutex_res = pthread_mutex_unlock(&client_mutex);
					if(mutex_res)
						printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				//Send client character
				fnct_res = send_client_player(fd, client_char);
				if(fnct_res){
					mutex_res = pthread_mutex_unlock(&client_mutex);
					if(mutex_res)
						printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				//Send our client the other players in the room w/ a message
				if(bool_new_rm_players){
					for(int i = 0; i < client_characters.size(); i++){
						//Character in the same room, w/ different client_char structure instance (different memory address)
						if(client_characters[i]->curr_room == client_char->curr_room && client_characters[i] != client_char){
							//Send our client this character
							fnct_res = send_client_player(fd, client_characters[i]);
							if(fnct_res){
								printf("Client %d: Failed to send a player character after CHANGEROOM\n", fd);
								mutex_res = pthread_mutex_unlock(&client_mutex);
								if(mutex_res)
									printf("Client %d: Failed to unlock mutex\n", fd);
								goto remove_free_and_close;
							}
						}
					}

					//Send one message for all additional players
					fnct_res = send_narration(fd, (char *)"There are other guests in this area.", client_char->name);
					if(fnct_res){
						printf("Client %d: Failed to send a narration message after CHANGEROOM\n", fd);
						mutex_res = pthread_mutex_unlock(&client_mutex);
						if(mutex_res)
							printf("Client %d: Failed to unlock mutex\n", fd);
						goto remove_free_and_close;
					}
				}

				//Send connections
				fnct_res = send_connections(fd, client_char->curr_room);
				if(fnct_res){
					mutex_res = pthread_mutex_unlock(&client_mutex);
					if(mutex_res)
						printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				mutex_res = pthread_mutex_unlock(&client_mutex);
				if(mutex_res){
					printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				goto again;
			}

			//[FIGHT] Type 3
			/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
			%%                 [PVPFIGHT] Type 4                   %%
			%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/			
			if(type == 4){ //send error, no PVP
				fnct_res = send_error(fd, (char *)"PVP is not supported on this server.", 8);
				if(fnct_res)
					goto remove_free_and_close;
				goto again;
			}
			//[LOOT] Type 5
		}
		/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
		%%                 [START] Type 6                      %%
		%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/	
		if(type == 6){
			printf("Client %d: Attempting to start...\n", fd);
			//Check the character status
			if(!strcmp(client_char->name, "uninit")){ //client_char is null, uninitalizied (strcmp returns 0 on equal)
				printf("Client %d: Attemping to start without creating character\n", fd);
				//Create and send error package: error: not ready
				fnct_res = send_error(fd, (char *)"You cannot start the game without creating a character.", 5);
				if(fnct_res){
					printf("Client %d: Failed to send error", fd);
					goto remove_free_and_close;
				}
			}
			if(client_char->flags & STARTED){
				printf("Client %d: Attemtping to start after having already started\n", fd);

				fnct_res = send_error(fd, (char *)"Already started.", 0);
				if(fnct_res){
					printf("Client %d: Failed to send error", fd);
					goto remove_free_and_close;
				}
				goto again;
			}else{
				//Set client character START flag to true
				client_char->flags |= STARTED;

				mutex_res = pthread_mutex_lock(&client_mutex);
				if(mutex_res){
					printf("Client %d: Failed to aquire mutex\n", fd);
					goto remove_free_and_close;
				}

				//Send [ROOM] => Player's Current Room && [CHARACTER] => Current Room Entity
				fnct_res = send_room_and_entity(fd, client_char->curr_room);
				if(fnct_res)
					goto remove_free_and_close;

				// Check for players in the room 
				bool bool_players_in_rm = 0;

				//Send existing players on the server notifications
				for(int i = 0; i < clients.size(); i++){
					//Send everyone in the starting room the client character and a narration message
					if(clients[i]->curr_room == client_char->curr_room && clients[i]->fd != fd){ 
						bool_players_in_rm = 1;

						//Send the player the started character
						fnct_res = send_client_player(clients[i]->fd, client_char);
						if(fnct_res){
							printf("Client %d: Failed to send character to player with fd %d\n", fd, clients[i]->fd);
						}

						//Send the player a message
						fnct_res = send_narration(clients[i]->fd, (char *)"A new guest has arrived to the lake.", clients[i]->name);
						if(fnct_res)
							printf("Client %d: Failed to send narration message to player with fd %d\n", fd, clients[i]->fd);

					}else if(clients[i]->fd != fd){
						//Send the player a message (this player isn't in the starting room but we will notify them of a new arrival)
						fnct_res = send_narration(clients[i]->fd, (char *)"A new guest has arrived to the lake.", clients[i]->name);
						if(fnct_res)
							printf("Client %d: Failed to send narration message to player with fd %d\n", fd, clients[i]->fd);
					}
				}

				//Send our client the existing characters in the room
				int total = 0;
				int successes = 0;
				if(bool_players_in_rm){
					for(int i = 0; i < client_characters.size(); i++){
						//We need to send this player to our client			//it is NOT our client character (different memory address)
						if(client_characters[i]->curr_room == client_char->curr_room && client_characters[i] != client_char){ 
							total += 1;
							fnct_res = send_client_player(fd, client_characters[i]);
							if(fnct_res){
								printf("Client %d: Failed to send player %s after start\n", fd, client_characters[i]->name);
							}else
								successes += 1;
						}
					}
				}

				printf("Client %d: Sent %d out of %d players to our client after START\n", fd, successes, total);

				//Send [CHARACTER] Type 10 - client character
				fnct_res = send_client_player(fd, client_char);
				if(fnct_res){
					mutex_res = pthread_mutex_unlock(&client_mutex);
					if(mutex_res)
						printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;	
				}

				//Send narration message
				fnct_res = send_narration(fd, (char *)"Welcome to the Lake: The past is never dead. It's not even past.", client_char->name);
				if(fnct_res){
					mutex_res = pthread_mutex_unlock(&client_mutex);
					if(mutex_res)
						printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				//Send [CONNECTION] Type 13
				fnct_res = send_connections(fd, client_char->curr_room);
				if(fnct_res){
					mutex_res = pthread_mutex_unlock(&client_mutex);
					if(mutex_res)
						printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				if(bool_players_in_rm){
					//Send our client a message about the other players
					fnct_res = send_narration(fd, (char *)"Say hello to the other guests visiting the Lake.", client_char->name);
					if(fnct_res){
						printf("Client %d: Failed to send narration after START\n", fd);
						mutex_res = pthread_mutex_unlock(&client_mutex);
						if(mutex_res)
							printf("Client %d: Failed to unlock mutex\n", fd);
						goto remove_free_and_close;
					}
				}
				
				mutex_res = pthread_mutex_unlock(&client_mutex);
				if(mutex_res){
					printf("Client %d: Failed to unlock mutex\n", fd);
					goto remove_free_and_close;
				}

				printf("Client %d: Ready to start, all initial information received.\n", fd);
				goto again;
			}
			
		}

		/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
		%%                [CHARACTER] Type 10                  %%
		%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
		else if(type == 10){
			// printf("Client %d: sending a character...\n", fd);
			if(strcmp(client_char->name, "uninit")){ //client character has been initialized (not zero, not equal)
				//Create and send error package: error: cannot create a character while playing
				fnct_res = send_error(fd, (char *)"Attempting to create a new character while playing.", 0);
				if(fnct_res)
					goto remove_free_and_close;
			}else{ //client character has not been initialized
				printf("Client %d: Reading client character...\n", fd);
				//Read character header
				if(recv(fd, client_char, 47, MSG_WAITALL) != 47){ //Leave out one byte because we already read the type
					printf("Client %d: Couldn't receive all 47 of the character header\n", fd);
					goto remove_free_and_close;
				}else{
					//Filter for fuzz
					fnct_res = check_name(client_char->name, strlen(client_char->name));
					if(fnct_res){
						fuzz_count += 1;
						printf("Client %d: Fuzz detected. Removing (#%d).\n", fd, fuzz_count);
						strncpy(client_char->name, "uninit", 7);
						goto remove_free_and_close;
					}

					//Check existing characters
					printf("Client %d: Checking against existing characters\n", fd);

					//Set up mutex lock - we are looking through a global vector here
					mutex_res = pthread_mutex_lock(&client_mutex);
					if(mutex_res){
						printf("Client %d: Could not aquire mutex\n", fd);
						goto remove_free_and_close; //
					}
					
					for(struct client_character *client : client_characters){
						if(!strcmp(client->name, client_char->name)){ //sent character has the same name as a character in the client_characters vector already
							printf("Client %d: Found existing character (%s). Sending error\n", fd, client->name);
							fnct_res = send_error(fd, (char *)"Attempting to create a player that already exists.", 2);
							if(fnct_res)
								printf("Client %d: Failed to send error after duplicate name error\n", fd);

							//Unlock mutex
							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res)
								printf("Client %d: Could not unlock mutex\n", fd);

							//Clear client_char
							strncpy(client_char->name, "uninit", 7);
							client_char->flags = static_cast<uint8_t>(~(ALIVE | JOIN_BATTLE | MONSTER | STARTED | READY));
							client_char->attack = 0;
							client_char->defense = 0;
							client_char->regen = 0;
							client_char->health = 0;
							client_char->gold = 0;
							client_char->curr_room = 0;
							client_char->desc_len = 0;
								
							//Goto again
							goto again;
						}
					}
					//Unlock mutex
					mutex_res = pthread_mutex_unlock(&client_mutex);
					if(mutex_res)
						printf("Client %d: Could not unlock mutex\n", fd);

					//Verify stats
					printf("Client %d: Verifying character stats...\n", fd);
					uint16_t sum = 0;
					sum += client_char->attack;
					sum += client_char->defense;
					sum += client_char->regen;

					if(sum > lurk_anestasha.init_pts){//REJECT
						printf("Client %d: Character stat total (%d) exceeds stat limit (%d). Rejecting.\n", fd, sum, lurk_anestasha.init_pts);
						
						//Clear client_char
						strncpy(client_char->name, "uninit", 7);
						client_char->flags = static_cast<uint8_t>(~(ALIVE | JOIN_BATTLE | MONSTER | STARTED | READY));
						client_char->attack = 0;
						client_char->defense = 0;
						client_char->regen = 0;
						client_char->health = 0;
						client_char->gold = 0;
						client_char->curr_room = 0;
						client_char->desc_len = 0;

						//Clear client (player)
						strncpy(client->name, "uninit", 7);
						client->curr_room = 0;
						client->fd = -1;

						//Create and send error package
						fnct_res = send_error(fd, (char *)"Chosen stats exceed the initial stat limit.", 4);
						if(fnct_res)
							goto remove_free_and_close;

						goto again;
					}else{//[ACCEPT] Type 8 => confirmation
						printf("Client %d: Accepting character with sum %d\n", fd, sum);
						printf("Client %d: Character desc_len %d\n", fd, client_char->desc_len);
						//Allocate space for the character description
						client_char->desc = (char *)malloc(client_char->desc_len + 1);
						if(!client_char->desc){
							printf("Client %d: Error in allocating space for character descriptionn\n");
							bool_client_char_desc = 0;							
							goto remove_free_and_close;
						}
						bool_client_char_desc = 1;
						client_char->desc[client_char->desc_len] = 0;
						//Read the character description
						if(recv(fd, client_char->desc, client_char->desc_len, MSG_WAITALL) != client_char->desc_len){
							printf("Client %d: Failed to receive all of the character description.\n", fd);
							free(client_char->desc);
							bool_client_char_desc = 0;
							goto remove_free_and_close;
						}else{
							//Fill out the rest of the character structure
							client_char->health = 100;
							client_char->gold = 93;
							client_char->curr_room = 1;
							//Set flags alive and ready to true
							client_char->flags |= (ALIVE | READY);
							//Set flags started and monster to false
							client_char->flags &= ~(MONSTER | STARTED);	
							printf("Client %d: Flags after initial set = %d\n", fd, client_char->flags);

							//Fill out our player structure
							strncpy(client->name, client_char->name, 32);
							printf("Client %d: player struct name = %s\n", fd, client->name);
							client->curr_room = 1;
							client->fd = fd;

							//Add client character to our vector (using mutex because the vector is global)
							mutex_res = pthread_mutex_lock(&client_mutex);
							if(mutex_res){
								printf("Client %d: Could not aquire mutex\n", fd);
								goto remove_free_and_close;
							}

							client_characters.push_back(client_char);
							clients.push_back(client);

							mutex_res = pthread_mutex_unlock(&client_mutex);
							if(mutex_res)
								printf("Client %d: Could not unlock mutex\n", fd);

							//Send ACCEPT (accepting type 10[CHARACTER])
							fnct_res = send_accept(fd, 10);
							if(fnct_res)
								goto remove_free_and_close;

							//Log character for spying and debugging
							printf("Client %d: Created character\n\t-%s\n\t\tAttack, Defense, Regen: %d, %d, %d\n\t\tCurrent Room: %d\n\t\tDescription: %s\n", fd, client_char->name, client_char->attack, client_char->defense, client_char->regen, client_char->curr_room, client_char->desc);
						}
					}
				}
			}
		}
		//[LEAVE] Type 12 => action, sent by client
		/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
		%%                 [LEAVE] Type 12                     %%
		%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
		else if(type == 12){ 
			mutex_res = pthread_mutex_lock(&client_mutex);
			if(mutex_res){
				printf("Client %d: Failed to aquire mutex\n", fd);
				goto remove_free_and_close;
			}

			int total_len = strlen(client_char->name) + 41;

			for(int i = 0; i < clients.size(); i++){
				//player is in clients current room
				if(clients[i]->curr_room == client_char->curr_room && clients[i]->fd != fd){
					char *msg = (char *)malloc(total_len + 1);
					if(!msg){
						printf("Client %d: Failed to allocate space for narration message\n", fd);
						mutex_res = pthread_mutex_unlock(&client_mutex);
						if(mutex_res)
							printf("Client %d: Failed to unlock mutex\n", fd);
						goto remove_free_and_close;
					}

				    fnct_res = snprintf(msg, total_len + 1, "Your fellow guest %s has left the lake.", client_char->name);
					if(fnct_res < 0 || (fnct_res >= total_len + 1)){
						printf("Cliend %d: Error in snprintf after LEAVE\n", fd);
						free(msg);
						mutex_res = pthread_mutex_unlock(&client_mutex);
						if(mutex_res)
							printf("Client %d: Failed to unlock mutex\n", fd);
						goto remove_free_and_close;
					}

					fnct_res = send_narration(clients[i]->fd, msg, clients[i]->name);
					if(fnct_res){
						printf("Client %d: Failed to send narration (w/ name) after LEAVE\n", fd);
						free(msg);
						mutex_res = pthread_mutex_unlock(&client_mutex);
						if(mutex_res)
							printf("Client %d: Failed to unlock mutex\n", fd);
						goto remove_free_and_close;
					}

					free(msg);

				}else if(clients[i]->fd != fd){ //player isn't in clients current room
					//message without name
					fnct_res = send_narration(clients[i]->fd, (char *)"A fellow guest has left the lake.", clients[i]->name);
					if(fnct_res)
						printf("Client %d: Failed to send narration to client %d after LEAVE\n", fd, clients[i]->fd);
				}
			}

			//Accept
			fnct_res = send_accept(fd, 12);
			if(fnct_res){
				mutex_res = pthread_mutex_unlock(&client_mutex);
				if(mutex_res)
					printf("Client %d: Failed to unlock mutex\n", fd);
				goto remove_free_and_close;
			}
			else
				printf("Client %d: Sent accept for [LEAVE]\n", fd);

			mutex_res = pthread_mutex_unlock(&client_mutex);
			if(mutex_res){
				printf("Client %d: Failed to unlock mutex\n", fd);
			}
			
			//Close
			goto remove_free_and_close;
		}

		// //These types are in the LURK protocol, but not sent by the client
		// else if(type == 7 || type == 8 || type == 9 || type == 11 || type == 13 || type == 14){
		// 	printf("Client %d: Sent a type that should only be sent by the server\n", fd);
		// 	//Send error
		// 	fnct_res = send_error(fd, (char *)"Client should not be sending this type.", 0);
		// 	if(fnct_res)
		// 		goto close_clientfd;
		// }

		//Type is not in the lurk protocol
		// else if( type <= 0 || type > 14){
		// 	printf("Client %d: Sent a type outside of the LURK protocol types\n", fd);
		// 	//Send error
		// 	fnct_res = send_error(fd, (char *)"Type is not specified by the LURK protocol.", 0);
		// 	if(fnct_res)
		// 		goto close_clientfd;
		// }
	}

remove_free_and_close:
	printf("Client %d: in remove_free_and_close\n", fd);
	int res;

	if(strcmp(client_char->name, "uninit")){ //only remove client if they have been added
		//Remove the client character from the global vector
		res = remove_client_char(fd, client_char->name);
		if(res)
			printf("Client %d: Error in remove_client_char() function. continuing...\n", fd);
		else
			printf("Client %d: finished running remove_client_char()\n", fd);

		if(bool_client_char_desc){
			free(client_char->desc);
			bool_client_char_desc = 0;
		}

	}

	//Free the dynamically allocated memory associated with that character
	if(bool_client_char){
		free(client_char);
		bool_client_char = 0;
	}
	//Free the dynamically allocated memory associated with the player
	if(bool_client){
		free(client);
		bool_client = 0;
	}
	//Free the dynamically allocated memory associated with the message buffer
	if(bool_client_mesg){
		free(client_mesg);
		bool_client_mesg = 0;
	}
			
	goto close_clientfd;

close_clientfd:
	printf("Client %d: in close_clientfd\n", fd);
	//Close the client connection
	res = close(fd);
	if(res)
		printf("Client %d: close() returned an error: %d\n", fd, res);
}

int main(int argc, char ** argv){
	uint16_t port = (testing == 0) ? persisent_port : testing_port;
	struct sockaddr_in sad;
	sad.sin_port = htons(port);
	sad.sin_addr.s_addr = INADDR_ANY;
	sad.sin_family = AF_INET;

	// connection - step 1
	int skt = socket(AF_INET, SOCK_STREAM, 0); 
	if(skt == -1){
		perror("socket");
		return 1;
	}
	// connection - step 2
	if( bind(skt, (struct sockaddr*)(&sad), sizeof(struct sockaddr_in)) ){
		perror("bind");
		return 1;
	}
	// connection - step 3
	if( listen(skt, 5) ){
		perror("listen");
		return 1;
	}

	vector<thread> threads;
	while(1){
		int client_fd;
		struct sockaddr_in client_address;
		socklen_t address_size = sizeof(struct sockaddr_in);

		// connection - step 4
		client_fd = accept(skt, (struct sockaddr *)(&client_address), &address_size);

		printf("Client %d: connected from address %s\n", client_fd, inet_ntoa(client_address.sin_addr));
		threads.push_back(thread(client_thread, client_fd));
	}
	
	return 0;
}
