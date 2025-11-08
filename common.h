/***********************************************************************
 *  File name   : common.h
 *  Description : Common definitions shared across encoding and decoding
 *                modules for the Steganography Project.
 *
 *                Contains:
 *                - Global constants
 *                - Shared macros used by both encode and decode modules
 *
 *                Constants:
 *                - MAGIC_STRING : Signature used to identify stego images
 ***********************************************************************/

 #ifndef COMMON_H
 #define COMMON_H
 
 /*----------------------------------------------------------------------
  *  Global Constants
  *--------------------------------------------------------------------*/
 
 /* Magic string used to verify whether an image contains hidden data */
 #define MAGIC_STRING "#*"
 
 #endif
 