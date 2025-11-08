/***********************************************************************
 *  File name   : types.h
 *  Description : Defines custom data types and enumerations used across
 *                all modules of the Steganography Project.
 *
 *                Contains:
 *                - Type aliases for unsigned integers
 *                - Enumerations for status codes
 *                - Enumerations for operation modes
 *
 *                Types:
 *                - uint
 *                - Status
 *                - OperationType
 ***********************************************************************/

 #ifndef TYPES_H
 #define TYPES_H
 
 /*----------------------------------------------------------------------
  *  Type Definitions
  *--------------------------------------------------------------------*/
 
 /* Unsigned integer alias */
 typedef unsigned int uint;
 
 /*----------------------------------------------------------------------
  *  Enumerations
  *--------------------------------------------------------------------*/
 
 /* Status codes returned by functions */
 typedef enum
 {
     e_success,
     e_failure
 } Status;
 
 /* Operation modes supported by the program */
 typedef enum
 {
     e_encode,
     e_decode,
     e_unsupported
 } OperationType;
 
 #endif
 