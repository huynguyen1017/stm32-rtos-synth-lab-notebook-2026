#ifndef SYNTH_CONFIG_H
#define SYNTH_CONFIG_H
/* Two-board integration is the default. Override to 1 for an isolated
   speaker test without the controller; rebuild before changing modes. */
#ifndef LINK_TEST_SEQUENCE
#define LINK_TEST_SEQUENCE 0
#endif
#endif
