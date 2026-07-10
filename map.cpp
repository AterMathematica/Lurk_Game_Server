#include "lurk_structs.h"
#include <cstring>

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                          ROOM 1 - [STARTING ROOM] => The Clearing                            %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 1  %%%*/
const char *en_one_desc = "A shadowy humanoid phantom composed of shifting shadows and an eerie glow emanating from its white eyes.";
const uint16_t en_one_desc_len = strlen(en_one_desc);

static const struct server_character en_one = {
    .type = 10,
    .name = "Corrupted Soul",
    .flags = ALIVE | MONSTER,
   .attack = 25,
   .defense = 20,
   .regen = 25,
   .health = 50,
   .gold = 6,
   .curr_room = 1,
   .desc_len = en_one_desc_len,
   .desc = en_one_desc
};

    /*%%%  Connections  %%%*/
const char *rmone_con_rmtwo_desc = "From this side of the door, you see what appears to be a vibrant and welcoming living room.";
const uint16_t rmone_con_rmtwo_desc_len = strlen(rmone_con_rmtwo_desc);
static const struct connection rmone_con_rmtwo = {
    .type = 13,
    .room_num = 2,
    .room_name = "Laura's Living Room",
    .desc_len = rmone_con_rmtwo_desc_len,
    .desc = rmone_con_rmtwo_desc
};

const char *rmone_con_rmthree_desc = "Through the door frame, you see a small and intimate birthday party.";
const uint16_t rmone_con_rmthree_desc_len = strlen(rmone_con_rmthree_desc);
static const struct connection rmone_con_rmthree = {
    .type = 13,
    .room_num = 3,
    .room_name = "Dale's Birthday Party",
    .desc_len = rmone_con_rmthree_desc_len,
    .desc = rmone_con_rmthree_desc
};

const char *rmone_con_rmfour_desc = "A small quaint theatre, its warm lights clinging to the door frame.";
const uint16_t rmone_con_rmfour_desc_len = strlen(rmone_con_rmfour_desc);
static const struct connection rmone_con_rmfour = {
    .type = 13,
    .room_num = 4,
    .room_name = "Rusy Lake Theatre",
    .desc_len = rmone_con_rmfour_desc_len,
    .desc = rmone_con_rmfour_desc
};

const char *rmone_con_rmfive_desc = "Is this a room? Or just an illusion?";
const uint16_t rmone_con_rmfive_desc_len = strlen(rmone_con_rmfive_desc);
static const struct connection rmone_con_rmfive = {
    .type = 13,
    .room_num = 5,
    .room_name = "The White Room",
    .desc_len = rmone_con_rmfive_desc_len,
    .desc = rmone_con_rmfive_desc
};

const char *rmone_con_rmsix_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmone_con_rmsix_desc_len = strlen(rmone_con_rmsix_desc);
static const struct connection rmone_con_rmsix = {
    .type = 13,
    .room_num = 6,
    .room_name = "Forest I",
    .desc_len = rmone_con_rmsix_desc_len,
    .desc = rmone_con_rmsix_desc
};
struct connection rm_one_connect_arr[] = {rmone_con_rmtwo, rmone_con_rmthree, rmone_con_rmfour, rmone_con_rmfive, rmone_con_rmsix};
   
    /*%%%  Room 1  %%%*/
const char *rm_one_desc = "In the heart of the forest, nestled among the towering guardians of slender trees, you find yourself in a small clearing enveloped in an ominous atmosphere. A thick blanket of fog settles across the damp forest floor. The trees seem to lean into each other, casting long, eerie shadows that dance across the landscape. What little moonlight shines struggles to penetrate the forest canopy. The air is heavy with an unsettling stillness, broken only by the occasional rustling of leaves and the distant hoot of an owl. Standing around you are several open doors; they are attached to nothing but the ground, yet each one holds a different room.";
const uint16_t rm_one_desc_len = strlen(rm_one_desc);
static const struct room rm_one = {
    .type = 9,
    .room_num = 1,
    .room_name = "The Clearing",
    .desc_len = rm_one_desc_len,
    .desc = rm_one_desc,

    .num_connect = 5,
    .connections = rm_one_connect_arr,
    .en = en_one
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                 ROOM 2 - Lauras Living Room                                  %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 2  %%%*/
const char *en_two_desc = "A dark-haired homicide detective in a brown suit examining the body of a deceased woman, laboriously searching the scene for any potential clues.";
const uint16_t en_two_desc_len = strlen(en_two_desc);
static const struct server_character en_two = {
    .type = 10,
    .name = "Dale Vandermeer",
    .flags = ALIVE,
   .attack = 40,
   .defense = 40,
   .regen = 40,
   .health = 100,
   .gold = 30,
   .curr_room = 2,
   .desc_len = en_two_desc_len,
   .desc = en_two_desc
};

    /*%%%  Connections  %%%*/
const char *rmtwo_con_rmone_desc = "This clearing looks familiar - you think it is the one you woke up in.";
const uint16_t rmtwo_con_rmone_desc_len = strlen(rmtwo_con_rmone_desc);
static const struct connection rmtwo_con_rmone = {
    .type = 13,
    .room_num = 1,
    .room_name = "The Clearing",
    .desc_len = rmtwo_con_rmone_desc_len,
    .desc = rmtwo_con_rmone_desc
};

const char *rmtwo_con_rmnine_desc = "Through this door, you can see the forest - where is this party being hosted?";
const uint16_t rmtwo_con_rmnine_desc_len = strlen(rmtwo_con_rmnine_desc);
static const struct connection rmtwo_con_rmnine = {
    .type = 13,
    .room_num = 9,
    .room_name = "Forest V",
    .desc_len = rmtwo_con_rmnine_desc_len,
    .desc = rmtwo_con_rmnine_desc
};
struct connection rm_two_connect_arr[] = {rmtwo_con_rmone, rmtwo_con_rmnine};

    /*%%%  Room 2  %%%*/
const char *rm_two_desc = "As you take your first step into the living room, the inviting atmosphere that was felt from outside the door vanishes as tragedy comes into view. The living room appears otherwise normal; a desk and bookshelf sit together on one wall, the couch and side table on another. As you take it all in, the bright geometric wallpaper slowly starts to lose its vibrancy, and the corpse of Laura Vanderboom comes into view. ";
const uint16_t rm_two_desc_len = strlen(rm_two_desc);
static const struct room rm_two = {
    .type = 9,
    .room_num = 2,
    .room_name = "Laura's Living Room",
    .desc_len = rm_two_desc_len,
    .desc = rm_two_desc,

    // .num_connect = 2,
    .num_connect = 1,
    .connections = rm_two_connect_arr,
    .en = en_two
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                              ROOM 3 - Dale's Birthday Party                                  %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 3  %%%*/
const char *en_three_desc = "A middle-aged mom with beautiful golden-brown hair. She is sitting at the table, wearing a blue dress and a festive party hat. Her warm smile exudes love and care, adding to the warm and inviting atmosphere. ";
const uint16_t en_three_desc_len = strlen(en_three_desc);
static const struct server_character en_three = {
    .type = 10,
    .name = "Dale's Mother",
    .flags = ALIVE,
   .attack = 15,
   .defense = 20,
   .regen = 15,
   .health = 85,
   .gold = 5,
   .curr_room = 3,
   .desc_len = en_three_desc_len,
   .desc = en_three_desc
};

    /*%%%  Connections  %%%*/
const char *rmthree_con_rmone_desc = "This clearing looks familiar - you think it is the one you woke up in.";
const uint16_t rmthree_con_rmone_desc_len = strlen(rmthree_con_rmone_desc);
static const struct connection rmthree_con_rmone = {
    .type = 13,
    .room_num = 1,
    .room_name = "The Clearing",
    .desc_len = rmthree_con_rmone_desc_len,
    .desc = rmthree_con_rmone_desc
};
const char *rmthree_con_rmnine_desc = "Through this door, you can see the forest - where is this party being hosted?";
const uint16_t rmthree_con_rmnine_desc_len = strlen(rmthree_con_rmnine_desc);
static const struct connection rmthree_con_rmnine = {
    .type = 13,
    .room_num = 9,
    .room_name = "Forest V",
    .desc_len = rmthree_con_rmnine_desc_len,
    .desc = rmthree_con_rmnine_desc
};

    /*%%%  Room 3  %%%*/
const char *rm_three_desc = "The walls are draped in pale pink floral wallpaper, and party flags hang from the ceiling. The blue, green, and yellow flags dance in the air as if they can hear the lively music escaping from the record player. Across from you, a table proudly presents a birthday cake and a gift wrapped in blue paper. As you look around, you see the only window in the room and take note of the heavy snowfall. Despite the seemingly poor weather, you are filled with a sense of warmth and welcome.";
const uint16_t rm_three_desc_len = strlen(rm_three_desc);
struct connection rm_three_connect_arr[] = {rmthree_con_rmone, rmthree_con_rmnine};
static const struct room rm_three = {
    .type = 9,
    .room_num = 2,
    .room_name = "Dale's Birthday Party",
    .desc_len = rm_three_desc_len,
    .desc = rm_three_desc,

    .num_connect = 2,
    .connections = rm_three_connect_arr,
    .en = en_three
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                              ROOM 4 - Rusty Lake Theatre                                     %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 4  %%%*/
const char *en_four_desc = "An elderly bald bartender with a bustling white mustache and eyebrows, clad in a gray vest and black blazer, his aura hinting at the depth behind his eyes.";
const uint16_t en_four_desc_len = strlen(en_four_desc);
static const struct server_character en_four = {
    .type = 10,
    .name = "The Barman",
    .flags = ALIVE,
   .attack = 40,
   .defense = 20,
   .regen = 10,
   .health = 75,
   .gold = 150,
   .curr_room = 3,
   .desc_len = en_four_desc_len,
   .desc = en_four_desc
};

    /*%%%  Connections  %%%*/
const char *rmfour_con_rmone_desc = "This clearing looks familiar - you think it is the one you woke up in.";
const uint16_t rmfour_con_rmone_desc_len = strlen(rmfour_con_rmone_desc);
static const struct connection rmfour_con_rmone = {
    .type = 13,
    .room_num = 1,
    .room_name = "The Clearing",
    .desc_len = rmfour_con_rmone_desc_len,
    .desc = rmfour_con_rmone_desc
};
const char *rmfour_con_rmeleven_desc = "You can smell the forest through the door - is that - the lake?";
const uint16_t rmfour_con_rmeleven_desc_len = strlen(rmfour_con_rmeleven_desc);
static const struct connection rmfour_con_rmeleven = {
    .type = 13,
    .room_num = 11,
    .room_name = "The Lake",
    .desc_len = rmfour_con_rmeleven_desc_len,
    .desc = rmfour_con_rmeleven_desc
};

    /*%%%  Room 4  %%%*/
const char *rm_four_desc = "This small, one-room theatre emanates an aura of nostalgia, yet the atmosphere is filled with a sense of unease, mystery, and destruction. The stage sits a few feet off the ground, in front of the deep blood-red colored curtain that seems to conceal secrets rather than performances. Across the room stands a bar with dimly lit shadows and a stoic bartender. In another corner lives a black piano, sturdy and appearing well loved. ";
const uint16_t rm_four_desc_len = strlen(rm_four_desc);
struct connection rm_four_connect_arr[] = {rmfour_con_rmone, rmfour_con_rmeleven};
static const struct room rm_four = {
    .type = 9,
    .room_num = 4,
    .room_name = "Rusty Lake Theatre",
    .desc_len = rm_four_desc_len,
    .desc = rm_four_desc,

    .num_connect = 2,
    .connections = rm_four_connect_arr,
    .en = en_four
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                   ROOM 5 - The White Room                                    %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 5  %%%*/
const char *en_five_desc = "A blonde woman with shoulder-length hair wears a long dress in green, blue, and orange with geometric patterns. Her energy exudes an uncertain aura, one of confusion and maybe even fear.";
const uint16_t en_five_desc_len = strlen(en_five_desc);
static const struct server_character en_five = {
    .type = 10,
    .name = "Laura Vanderboom",
    .flags = ALIVE,
   .attack = 25,
   .defense = 20,
   .regen = 25,
   .health = 10,
   .gold = 0,
   .curr_room = 5,
   .desc_len = en_five_desc_len,
   .desc = en_five_desc
};

    /*%%%  Connections  %%%*/
const char *rmfive_con_rmone_desc = "This clearing looks familiar - you think it is the one you woke up in.";
const uint16_t rmfive_con_rmone_desc_len = strlen(rmfive_con_rmone_desc);
static const struct connection rmfive_con_rmone = {
    .type = 13,
    .room_num = 1,
    .room_name = "The Clearing",
    .desc_len = rmfive_con_rmone_desc_len,
    .desc = rmfive_con_rmone_desc
};
const char *rmfive_con_rmseven_desc = "Through this door you can see the forest, extending forward like this room doesn’t exist.";
const uint16_t rmfive_con_rmseven_desc_len = strlen(rmfive_con_rmseven_desc);
static const struct connection rmfive_con_rmseven = {
    .type = 13,
    .room_num = 7,
    .room_name = "Forest III",
    .desc_len = rmfive_con_rmseven_desc_len,
    .desc = rmfive_con_rmseven_desc
};

    /*%%%  Room 5  %%%*/
const char *rm_five_desc = "Your first step into this room is disorienting, as the entirety of the room—the tables, the chairs, the small bed, and all of the adorning future—is bright, sanitary white. As you struggle to process the lack of color or warmth, you begin to piece together that you are standing in an inpatient suite—did someone live here?";
const uint16_t rm_five_desc_len = strlen(rm_five_desc);
struct connection rm_five_connect_arr[] = {rmfive_con_rmone, rmfive_con_rmseven};
static const struct room rm_five = {
    .type = 9,
    .room_num = 5,
    .room_name = "The White Room",
    .desc_len = rm_five_desc_len,
    .desc = rm_five_desc,

    .num_connect = 2,
    .connections = rm_five_connect_arr,
    .en = en_five
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                      ROOM 6 - Forest I                                       %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
     /*%%%  Entity 6  %%%*/
const char *en_six_desc = "An older woman with white hair in a bun, wearing a lab coat and glasses. She appears exhausted by the weight of knowledge she carries in her mind.";
const uint16_t en_six_desc_len = strlen(en_six_desc);
static const struct server_character en_six = {
    .type = 10,
    .name = "Rose Vanderboom",
    .flags = ALIVE,
   .attack = 30,
   .defense = 20,
   .regen = 20,
   .health = 75,
   .gold = 5,
   .curr_room = 6,
   .desc_len = en_six_desc_len,
   .desc = en_six_desc
};

    /*%%%  Connections  %%%*/
const char *rmsix_con_rmone_desc = "This clearing looks familiar - you think it is the one you woke up in.";
const uint16_t rmsix_con_rmone_desc_len = strlen(rmsix_con_rmone_desc);
static const struct connection rmsix_con_rmone = {
    .type = 13,
    .room_num = 1,
    .room_name = "The Clearing",
    .desc_len = rmsix_con_rmone_desc_len,
    .desc = rmsix_con_rmone_desc
};
const char *rmsix_con_rmeight_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmsix_con_rmeight_desc_len = strlen(rmsix_con_rmeight_desc);
static const struct connection rmsix_con_rmeight = {
    .type = 13,
    .room_num = 8,
    .room_name = "Forest II",
    .desc_len = rmsix_con_rmeight_desc_len,
    .desc = rmsix_con_rmeight_desc
};

    /*%%%  Room 6  %%%*/
const char *rm_six_desc = "Amidst the seemingly endless sprawl of foliage, you find yourself in front of a solemn tree with deep gray bark and precious blossoms. What little moonlight is capable of piercing the canopy casts a shimmery glow across the blossoms, revealing the deep pinks and silvery whites that construct them. Shadows dance around this tree, and the neighboring branches gently sway, protecting the secrets of the forest.";
const uint16_t rm_six_desc_len = strlen(rm_six_desc);
struct connection rm_six_connect_arr[] = {rmsix_con_rmone, rmsix_con_rmeight};
static const struct room rm_six = {
    .type = 9,
    .room_num = 6,
    .room_name = "Forest I",
    .desc_len = rm_six_desc_len,
    .desc = rm_six_desc,

    .num_connect = 2,
    .connections = rm_six_connect_arr,
    .en = en_six
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                     ROOM 7 - Forest III                                      %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 7  %%%*/
const char *en_seven_desc = "A red-haired girl with milky white eyes stands solemnly in a brown dress. A frog sits atop her head, and her facial expression is blank. ";
const uint16_t en_seven_desc_len = strlen(en_seven_desc);
static const struct server_character en_seven = {
    .type = 10,
    .name = "Elizabeth Eilander",
    .flags = ALIVE,
   .attack = 20,
   .defense = 10,
   .regen = 20,
   .health = 120,
   .gold = 10,
   .curr_room = 7,
   .desc_len = en_seven_desc_len,
   .desc = en_seven_desc
};

    /*%%%  Connections  %%%*/
const char *rmseven_con_rmfive_desc = "Is this a room? Or just an illusion?";
const uint16_t rmseven_con_rmfive_desc_len = strlen(rmseven_con_rmfive_desc);
static const struct connection rmseven_con_rmfive = {
    .type = 13,
    .room_num = 5,
    .room_name = "The White Room",
    .desc_len = rmseven_con_rmfive_desc_len,
    .desc = rmseven_con_rmfive_desc
};
const char *rmseven_con_rmeight_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmseven_con_rmeight_desc_len = strlen(rmseven_con_rmeight_desc);
static const struct connection rmseven_con_rmeight = {
    .type = 13,
    .room_num = 8,
    .room_name = "Forest II",
    .desc_len = rmseven_con_rmeight_desc_len,
    .desc = rmseven_con_rmeight_desc
};
const char *rmseven_con_rmten_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmseven_con_rmten_desc_len = strlen(rmseven_con_rmten_desc);
static const struct connection rmseven_con_rmten = {
    .type = 13,
    .room_num = 10,
    .room_name = "Forest IV",
    .desc_len = rmseven_con_rmten_desc_len,
    .desc = rmseven_con_rmten_desc
};

    /*%%%  Room 7  %%%*/
const char *rm_seven_desc = "As you creep further into the forest, your uncertainty grows, and you feel increasingly more watched. Trying to push past the feeling, you take in your surroundings. A small beam of moonlight glistens across a tranquil pond, its surface adorned with tiny ripples and algae. A symphony of frog calls and songs echo into the night. Tadpoles dart from edge to edge, gently stirring motion into the ripples and algae.";
const uint16_t rm_seven_desc_len = strlen(rm_seven_desc);
struct connection rm_seven_connect_arr[] = {rmseven_con_rmfive, rmseven_con_rmeight, rmseven_con_rmten};
static const struct room rm_seven = {
    .type = 9,
    .room_num = 7,
    .room_name = "Forest III",
    .desc_len = rm_seven_desc_len,
    .desc = rm_seven_desc,

    .num_connect = 3,
    .connections = rm_seven_connect_arr,
    .en = en_seven
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                      ROOM 8 - Forest II                                      %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 8  %%%*/
const char *en_eight_desc = "A human figure with a deer head, clad in a smart suit with vibrant green pants, an orange blazer, and a light brown vest - he seems distinguished.";
const uint16_t en_eight_desc_len = strlen(en_eight_desc);
static const struct server_character en_eight = {
    .type = 10,
    .name = "Mr. Deer",
    .flags = ALIVE,
   .attack = 40,
   .defense = 50,
   .regen = 50,
   .health = 150,
   .gold = 200,
   .curr_room = 8,
   .desc_len = en_eight_desc_len,
   .desc = en_eight_desc
};

    /*%%%  Connections  %%%*/
const char *rmeight_con_rmsix_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmeight_con_rmsix_desc_len = strlen(rmeight_con_rmsix_desc);
static const struct connection rmeight_con_rmsix = {
    .type = 13,
    .room_num = 6,
    .room_name = "Forest I",
    .desc_len = rmeight_con_rmsix_desc_len,
    .desc = rmeight_con_rmsix_desc
};
const char *rmeight_con_rmseven_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmeight_con_rmseven_desc_len = strlen(rmeight_con_rmseven_desc);
static const struct connection rmeight_con_rmseven = {
    .type = 13,
    .room_num = 7,
    .room_name = "Forest III",
    .desc_len = rmeight_con_rmseven_desc_len,
    .desc = rmeight_con_rmseven_desc
};
const char *rmeight_con_rmnine_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmeight_con_rmnine_desc_len = strlen(rmeight_con_rmnine_desc);
static const struct connection rmeight_con_rmnine = {
    .type = 13,
    .room_num = 9,
    .room_name = "Forest V",
    .desc_len = rmeight_con_rmnine_desc_len,
    .desc = rmeight_con_rmnine_desc
};
const char *rmeight_con_rmten_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmeight_con_rmten_desc_len = strlen(rmeight_con_rmten_desc);
static const struct connection rmeight_con_rmten = {
    .type = 13,
    .room_num = 10,
    .room_name = "Forest IV",
    .desc_len = rmeight_con_rmten_desc_len,
    .desc = rmeight_con_rmten_desc
};

    /*%%%  Room 8  %%%*/
const char *rm_eight_desc = "As you’re making your way through the forest, a sudden drop in temperature sends a shiver down your spine. A cold chill envelops the air and embraces you, seeping into your bones with an eerie intensity. Despite the unexplained cold, your surroundings appear mostly unchanged; familiar trees loom in what little moonlight is available, and the feeling of being watched remains unshakable.";
const uint16_t rm_eight_desc_len = strlen(rm_eight_desc);
struct connection rm_eight_connect_arr[] = {rmeight_con_rmsix, rmeight_con_rmseven, rmeight_con_rmnine, rmeight_con_rmten};
static const struct room rm_eight = {
    .type = 9,
    .room_num = 8,
    .room_name = "Forest II",
    .desc_len = rm_eight_desc_len,
    .desc = rm_eight_desc,

    .num_connect = 4,
    .connections = rm_eight_connect_arr,
    .en = en_eight
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                      ROOM 9 - Forest V                                       %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity 9  %%%*/
const char *en_nine_desc = "An elderly gentleman in a green suit and a red tie sits in a rocking chair, wearing a party hat and holding a drink. He sways gently to the distant sound of a playing record.";
const uint16_t en_nine_desc_len = strlen(en_nine_desc);
static const struct server_character en_nine = {
    .type = 10,
    .name = "Dale's Grandfather",
    .flags = ALIVE,
   .attack = 30,
   .defense = 10,
   .regen = 10,
   .health = 60,
   .gold = 50,
   .curr_room = 9,
   .desc_len = en_nine_desc_len,
   .desc = en_nine_desc
};

    /*%%%  Connections  %%%*/
const char *rmnine_con_rmtwo_desc = "This appears to be a vibrant and welcoming living room. Why is there a door here?";
const uint16_t rmnine_con_rmtwo_desc_len = strlen(rmnine_con_rmtwo_desc);
static const struct connection rmnine_con_rmtwo = {
    .type = 13,
    .room_num = 2,
    .room_name = "Laura's Living Room",
    .desc_len = rmnine_con_rmtwo_desc_len,
    .desc = rmnine_con_rmtwo_desc
};
const char *rmnine_con_rmthree_desc = "You can hear the sound of a party on the other side of the door - is this where the record playing is coming from?";
const uint16_t rmnine_con_rmthree_desc_len = strlen(rmnine_con_rmthree_desc);
static const struct connection rmnine_con_rmthree = {
    .type = 13,
    .room_num = 3,
    .room_name = "Dale's Birthday Party",
    .desc_len = rmnine_con_rmthree_desc_len,
    .desc = rmnine_con_rmthree_desc
};
const char *rmnine_con_rmeight_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmnine_con_rmeight_desc_len = strlen(rmnine_con_rmeight_desc);
static const struct connection rmnine_con_rmeight = {
    .type = 13,
    .room_num = 8,
    .room_name = "Forest II",
    .desc_len = rmnine_con_rmeight_desc_len,
    .desc = rmnine_con_rmeight_desc
};

    /*%%%  Room 9  %%%*/
const char *rm_nine_desc = "Venturing deeper into the forest, the symphony of owls singing grows louder. The slight breeze makes the leaves rustle, but the layer of fog seems unbothered by its persistence. As you take your next few steps, you begin to hear the faint sound of a record player, but its origin remains a mystery - is it even there at all?";
const uint16_t rm_nine_desc_len = strlen(rm_nine_desc);
struct connection rm_nine_connect_arr[] = {rmnine_con_rmtwo, rmnine_con_rmthree, rmnine_con_rmeight};
static const struct room rm_nine = {
    .type = 9,
    .room_num = 9,
    .room_name = "Forest V",
    .desc_len = rm_nine_desc_len,
    .desc = rm_nine_desc,

    .num_connect = 3,
    .connections = rm_nine_connect_arr,
    .en = en_nine
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                     ROOM 10 - Forest IV                                      %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity X  %%%*/
const char *en_ten_desc = "A woman in a brown overdress with blue sleeves who exudes a nurturing presence. Her striped multicolored head covering adds to her warm aura, creating a comforting and caring atmosphere around her.";
const uint16_t en_ten_desc_len = strlen(en_ten_desc);
static const struct server_character en_ten = {
    .type = 10,
    .name = "Caroline Eilander",
    .flags = ALIVE,
   .attack = 25,
   .defense = 20,
   .regen = 25,
   .health = 10,
   .gold = 0,
   .curr_room = 10,
   .desc_len = en_ten_desc_len,
   .desc = en_ten_desc
};

    /*%%%  Connections  %%%*/
const char *rmten_con_rmseven_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmten_con_rmseven_desc_len = strlen(rmten_con_rmseven_desc);
static const struct connection rmten_con_rmseven = {
    .type = 13,
    .room_num = 7,
    .room_name = "Forest III",
    .desc_len = rmten_con_rmseven_desc_len,
    .desc = rmten_con_rmseven_desc
};
const char *rmten_con_rmeight_desc = "This forest seems to extend forever; what lies at the end? Is there an end?";
const uint16_t rmten_con_rmeight_desc_len = strlen(rmten_con_rmeight_desc);
static const struct connection rmten_con_rmeight = {
    .type = 13,
    .room_num = 8,
    .room_name = "Forest II",
    .desc_len = rmten_con_rmeight_desc_len,
    .desc = rmten_con_rmeight_desc
};
const char *rmten_con_rmeleven_desc = "You can see the shimmer of the sun rippling across the top of the lake.";
const uint16_t rmten_con_rmeleven_desc_len = strlen(rmten_con_rmeleven_desc);
static const struct connection rmten_con_rmeleven = {
    .type = 13,
    .room_num = 11,
    .room_name = "The Lake",
    .desc_len = rmten_con_rmeleven_desc_len,
    .desc = rmten_con_rmeleven_desc
};

    /*%%%  Room 10  %%%*/
const char *rm_ten_desc = "As you step further into this section of the forest, you hear a soft constant hum growing louder. Soon, you are surrounded by the fluttering of countless moths: every surface seems to breathe with life and dance with the forest. The trees, once distinguishable by their unique bark, now appear twisted and full of motion, covered in a shifting layer of undulating moths. ";
const uint16_t rm_ten_desc_len = strlen(rm_ten_desc);
struct connection rm_ten_connect_arr[] = {rmten_con_rmseven, rmten_con_rmeight, rmten_con_rmeleven};
static const struct room rm_ten = {
    .type = 9,
    .room_num = 10,
    .room_name = "Forest IV",
    .desc_len = rm_ten_desc_len,
    .desc = rm_ten_desc,

    .num_connect = 3,
    .connections = rm_ten_connect_arr,
    .en = en_ten
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                                      ROOM 11 - The Lake                                      %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
    /*%%%  Entity X  %%%*/
const char *en_eleven_desc = "Dressed in tan pants, a striking red blazer, and a distinguished brown vest, his head resembles that of an owl, complete with piercing gold eyes. Radiating authority and wisdom, he effortlessly calls your attention.";
const uint16_t en_eleven_desc_len = strlen(en_eleven_desc);
static const struct server_character en_eleven = {
    .type = 10,
    .name = "Mr. Owl",
    .flags = ALIVE,
   .attack = 50,
   .defense = 50,
   .regen = 50,
   .health = 200,
   .gold = 0,
   .curr_room = 11,
   .desc_len = en_eleven_desc_len,
   .desc = en_eleven_desc
};

    /*%%%  Connections  %%%*/
const char *rmeleven_con_rmfour_desc = "A piano melody plays through a sturdy door.";
const uint16_t rmeleven_con_rmfour_desc_len = strlen(rmeleven_con_rmfour_desc);
static const struct connection rmeleven_con_rmfour = {
    .type = 13,
    .room_num = 4,
    .room_name = "Rusty Lake Theatre",
    .desc_len = rmeleven_con_rmfour_desc_len,
    .desc = rmeleven_con_rmfour_desc
};
const char *rmeleven_con_rmten_desc = "Back into the ever-watching forest.";
const uint16_t rmeleven_con_rmten_desc_len = strlen(rmeleven_con_rmten_desc);
static const struct connection rmeleven_con_rmten = {
    .type = 13,
    .room_num = 10,
    .room_name = "Forest IV",
    .desc_len = rmeleven_con_rmten_desc_len,
    .desc = rmeleven_con_rmten_desc
};

    /*%%%  Room x  %%%*/
const char *rm_eleven_desc = "As you step out of the forest and onto the beach, the layer of fog seems to get thicker with each step, obscuring details and heightening your sense of unease. Several feet into the lake, a shadowy figure stands tall and motionless, its body pointed in your direction. The air is heavy with anticipation - the lake is waiting for you.";
const uint16_t rm_eleven_desc_len = strlen(rm_eleven_desc);
struct connection rm_eleven_connect_arr[] = {rmeleven_con_rmfour, rmeleven_con_rmten};
static const struct room rm_eleven = {
    .type = 9,
    .room_num = 11,
    .room_name = "The Lake",
    .desc_len = rm_eleven_desc_len,
    .desc = rm_eleven_desc,

    .num_connect = 2,
    .connections = rm_eleven_connect_arr,
    .en = en_eleven
};

struct room rooms[] = {
    rm_one,
    rm_two,
    rm_three,
    rm_four,
    rm_five,
    rm_six,
    rm_seven,
    rm_eight,
    rm_nine,
    rm_ten,
    rm_eleven
};

/*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%                   ROOM TEMPLATE                   %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*/
//     /*%%%  Entity X  %%%*/
// const char *en_xxx_desc = "";
// const uint16_t en_xxx_desc_len = strlen(en_xxx_desc);
// static const struct server_character en_xxx = {
//     .type = 10,
//     .name = "",
//     .flags = ,
//    .attack = ,
//    .defense = ,
//    .regen = ,
//    .health = ,
//    .gold = ,
//    .curr_room = xxx,
//    .desc_len = en_xxx_desc_len,
//    .desc = en_xxx_desc
// };

//     /*%%%  Connections  %%%*/
// const char *rmxxx_con_rm^^^_desc = "";
// const uint16_t rmxxx_con_rm^^^_desc_len = strlen(rmxxx_con_rm^^^_desc);
// static const struct connection rmxxx_con_rm^^^ = {
//     .type = 13,
//     .room_num = ,
//     .room_name = "",
//     .desc_len = rmxxx_con_rm^^^_desc_len,
//     .desc = rmxxx_con_rm^^^_desc
// };

//     /*%%%  Room x  %%%*/
// const char *rm_xxx_desc = "";
// const uint16_t rm_xxx_desc_len = strlen(rm_xxx_desc);
// int rm_xxx_connect_arr[] = {};
// static const struct room rm_xxx = {
//     .type = 9,
//     .room_num = xxx,
//     .room_name = "",
//     .desc_len = rm_xxx_desc_len,
//     .desc = rm_xxx_desc,

//     .num_connect = ,
//     .connections = rm_xxx_connect_arr,
//     .en = en_xxx
// };