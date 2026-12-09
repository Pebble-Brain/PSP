# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "/Users/tom/Library/CloudStorage/OneDrive-QueenslandUniversityofTechnology/systemprogrammierung/git/PSP/Versuch3/SPOS/out/SPOS/Release.eep"
  "/Users/tom/Library/CloudStorage/OneDrive-QueenslandUniversityofTechnology/systemprogrammierung/git/PSP/Versuch3/SPOS/out/SPOS/Release.hex"
  "/Users/tom/Library/CloudStorage/OneDrive-QueenslandUniversityofTechnology/systemprogrammierung/git/PSP/Versuch3/SPOS/out/SPOS/Release.lss"
  "/Users/tom/Library/CloudStorage/OneDrive-QueenslandUniversityofTechnology/systemprogrammierung/git/PSP/Versuch3/SPOS/out/SPOS/Release.srec"
  "/Users/tom/Library/CloudStorage/OneDrive-QueenslandUniversityofTechnology/systemprogrammierung/git/PSP/Versuch3/SPOS/out/SPOS/Release.usersignatures"
  )
endif()
