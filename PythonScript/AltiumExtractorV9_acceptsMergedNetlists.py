# -*- coding: utf-8 -*-
"""
Created on Wed Aug  9 12:59:03 2023

@author: marsanns

  ******************************************************************************
  * @brief   Python script that converts ALTIUM compatible NETLIST into H file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************

"""

# the purpose is to automate the board information as C usable names, and associate it with the Pin naming extraction.
# next step will be the translation tables for shields and add-on boards, this will make things even easier.
# computers can browse and itterate fast, let's use them!

# we read the elements by chip name
#from SebCore import IsValidBoardCPN, dfGetFirstValueMatch, dfGetAllValueMatch, dfRankFilesbyDateNewestFirst # common functions to all Seb scripts
import copy, sys, time #re, os, #call its function using re.xxx()
import pandas as pd

t_start = time.process_time()
path = './Altium/'
# default filename if run from IDE without passing parameters
# these files were used to model the code with real life examples
#netfilename = 'MB1803-MiniBoard1.NET' # OK
#netfilename = 'MB1166.NET' # No microcontroller add-on board (to be supported later)
#netfilename = 'MB1225.NET' # OK DK rich one Multiple MCU : We decided not to support this
#netfilename = 'MB1280.NET' # No microcontroller add-on fanout board
#netfilename = 'MB1319.NET' # KO multiple target STM32 declared, script will refuse to work. Disable the other STM32 first
#netfilename = 'MB1381.NET' # multiple STM32, not supported
#netfilename = 'MB2095.NET' # multiple STM32
#netfilename = 'MB1736.NET' # Viper DK
#netfilename = 'MB1932.NET' # U0 NUCLEO
#netfilename = 'MB1933.NET' # U0 DK
#netfilename = 'MB2095 1.NET' # Naquada V2
#netfilename = 'MB2222.NET'
#netfilename = 'MB2138_RC6.NET'
#netfilename = 'MB1918C_Netlist.NET'
#THESE ARE THE SHIELDS

#netfilename = 'X-NUCLEO-IKS4A1.NET'

#netfilename = 'MB2064-RC1_BLENNY.NET'

#netfilename = 'merged.net' # Viper DK
#netfilename = 'merged5.net' # WBA6Mini + Mezza + Shield + CEB
#netfilename = 'Merged_1905_2244_1242.NET' # MB1905 (NUCLEO-144 Coyotte V8) + MB2244 Carte M2 to xSPI adapter + MB1242 Carte mémoire avec MX25LW512
#netfilename = 'Merged_1905_1927.NET'
#netfilename = 'Merged_1905_1928.NET'
#netfilename = 'MB1635E02_Netlist.NET'
#netfilename = 'MB2067_NUCLEO-G564RE.NET'
#netfilename = 'Merged_2095_2282.NET'
#netfilename = 'Merged_MB1918C_1860.NET'
netfilename = 'MB2310.NET'

# this was added for netlist which SB no pop is not properly fit in netlist
Force_SB_OFF = list()
# now put inside the NET file Force_SB_OFF = ['SB2_XN','SB3_XN','SB4_XN','SB7_XN','SB8_XN','SB18_XN','SB19_XN','SB42_XN','SB43_XN','SB24_XN','SB26_XN','SB10_M2','SB12_M2','SB14_M2','SB18_M2','SB20_M2','SB27_M2','SB28_M2','SB29_M2','SB40_M2','SB41_M2','SB42_M2','SB47_M2']

# get the config file from script passing arguments
nb_args = len(sys.argv)
print('nb_args=',nb_args)
if nb_args < 2:
    print('Default file using ', end=' ')
else:
    netfilename = str(sys.argv[1])
    netfilename = netfilename.lower()
    if not('.net' in netfilename):
        netfilename = netfilename + '.net'

print("Netlist file:", netfilename)

#sys.exit()

hfilename = netfilename.replace('.','_')
hfilename = hfilename + '.h'
hfilelines = list() # this will be copied to header C file
hwirelines = list() # collect all the generated #define

text = hfilename.replace('.','_')
text = hfilename.replace('-','_')
hfilelines.append('// header file\r')
hfilelines.append('#ifndef '+ text +'\r')
hfilelines.append('#define '+ text +'\r\r')
hfilelines.append('typedef enum { // The component names \r')
hfilelines.append('NoNetComponent = 0, // no compoent, end of component cluster\r')

# not needed yet cfilelines = list() # this will be copied to source C file
def dfGetFirstValueMatch_db(ColKey,key,ColValue, match = False):

    key = str(key)
    for i in range(len(dfl)):
        cp = str(dfl[ColKey][i]) # force a string
        if not(key) in cp:
            continue
        if (match == True) and (cp != key):
            #print(cp,'!=',key)
            continue
        value = dfl[ColValue][i]
        return value
        #print('CPN =', cp,'Mat', value)
    return None


# MCD PARTS DATABASE RELATED ADD-ON
DB_TextLines = list()
lib_filename = 'MCD_PARTS_database.xlsx'
lib_path = './Thierry/lib/'
dfl = pd.read_excel(lib_path + lib_filename, header = 0, index_col='Internal_Part_Number')


def dbaseDig(reference, debug = False):
    # we dig the part database for more info in readable format
    # default to C code syntax
    # dfGetFirstValueMatch(df,ColKey,key,ColValue, match = False):
#    print()
    if debug : print('reference:', reference)
    description = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Description', True)  # if false, must be a string
    if pd.isna(description):
        description = 'No Description'
    if debug : print('description:', description)
    manufacturer = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Manufacturer', True)
    if pd.isna(manufacturer):
        manufacturer = 'Manufacturer unknown'
    if debug : print('manufacturer:', manufacturer)
    package = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Package', True)
    if pd.isna(package):
        package = 'package unknown'
    if debug : print('package:', package)
    #requester_name = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Requester_Name', True)
    #request_date = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Request_Date', True)
    # eccn_eu =
    #eccn_us =
    textline = ', ' + str(description) + ' in ' + str(package) + ' from ' + str(manufacturer)
    return textline

def dbaseDig4DataBrief(reference, debug = False):
    # we dig the part database for more info in readable format
    # default to C code syntax
    # dfGetFirstValueMatch(df,ColKey,key,ColValue, match = False):
    excluded = [ 'Capacitor', 'Resistor', 'Inductor', 'Diode', 'Transistor', 'Welcome_Letter', 'Packaging', 'Mechanical']

    part_type = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Part_Type', True)
    if pd.isna(part_type):
        part_type = 'part type unknown'
    if debug : print('part type:', part_type)
    if part_type in excluded : return ''

    if debug : print('reference:', reference)
    description = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Description', True)  # if false, must be a string
    if pd.isna(description):
        description = 'No Description'

    # Extra filtering
    if 'Header,' in description : return ''
    if 'ESD' in description : return ''
    if 'LDO,' in description : return ''

    if debug : print('description:', description)

    manufacturer = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Manufacturer', True)
    if pd.isna(manufacturer):
        manufacturer = 'Manufacturer unknown'
    if debug : print('manufacturer:', manufacturer)

#    package = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Package', True)
#    if pd.isna(package):
#        package = 'package unknown'
#    if debug : print('package:', package)

    #requester_name = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Requester_Name', True)
    #request_date = dfGetFirstValueMatch_db('Schematic_Symbol_Ref', reference, 'Request_Date', True)
    # eccn_eu =
    #eccn_us =
    textline = part_type.ljust(16) + ': ' + str(description) + ' (' + str(manufacturer) + ' ' + reference + ')'
    return textline



# hunt for MCU pin
portnames = 'ABCDEFGHIJKLMNOPRSTUVWXYZ'

# Transform PA12 ==> PA_12 for valid pin names
# Transform PQ13 into PQ_13 if valid port
def Format_MatlabSTM32PinNameFormat(pinname):
    if len(pinname)<3: # a pin name has at least 3 characters
        return ''
    if pinname[0] != 'P':
        return ''
    if not (pinname[1] in portnames):
        return ''
    if not (pinname[2:].isdigit()):
        return ''
    return pinname[0:2] + '_' + pinname[2:]

print("start")
component2cp = { }
componentlistlines = list()
netlistlines = list()

target_STM32s = list() # new, we sweep for STM32 than ask which one is the SW target.
STM32_part_values = list() # new

target_STM32 = ''
STM32_part_value = ''

# read the whole NET text file and place all text lines in a string list
with open(path+netfilename,'r') as f:
    lines = f.readlines()

if len(lines) == 0:
    print('could not read the file, is it empty?')
    sys.exit()

component_list_found = False
wire_list_found = False


def IsValidPartValue(part_value):

    if (( part_value.startswith('U')) or
        ( part_value.startswith('J')) or
        ( part_value.startswith('CN')) or
        ( part_value.startswith('B')) or
        ( part_value.startswith('TP')) or
        ( part_value.startswith('LD')) ):
        return True

    return False

#LED_red                         LD2            LED_0603_OSRAM_LS-Q976-NR-1_R
# This list all the detected components
part2ref = {}
partValues = list()
Databrief = list()

for line in lines:
    if len(line.strip()): # if the string is not empty

    # this patch is to manually tell which SB to consider as no pop (DNM do not mount)
        if line.startswith('Force_SB_OFF'): # for now only one line please
            line = line.replace('\n','')
            line = line.replace(' ','')
            #force_off = line.replace('Force_SB_OFF','').split(',')
            Force_SB_OFF = line.replace('Force_SB_OFF','').split(',')

            #print('NET Force_SB_OFF   ', force_off)
            #print('Script Force_SB_OFF', Force_SB_OFF)
            #if (set(force_off) == set(Force_SB_OFF)):
            #    print('are equal')
            #else:
            #    print('are different ', )
                #Force_SB_OFF = ['SB2_XN','SB3_XN','SB4_XN','SB7_XN','SB8_XN','SB18_XN','SB19_XN','SB42_XN','SB43_XN','SB24_XN','SB26_XN','SB10_M2','SB12_M2','SB14_M2','SB18_M2','SB20_M2','SB27_M2','SB28_M2','SB29_M2','SB40_M2','SB41_M2','SB42_M2','SB47_M2']
            #q = input('hit enter to continue...')
            continue

        if '<<< Component List >>>' in line : # we reached the component list
            print('found component list')
            component_list_found = True
            continue
        if '<<< Wire List >>>' in line: # we reached the wire list
            print('found wire list')
            wire_list_found = True
            break
        if component_list_found:
            #print(line)
            #continue
            #words = line.split()


#00000000001111111111222222222233333333334444444444555555555566666666666
#01234567890123456789012345678901234567890123456789012345678901234567890
#NUCLEO_LOGO                     NUCLEO_LO      NUCLEO-LOGO-5mm
#Header 3pin SMD for QVAR electrodeQVAR1          Header_3pin_SMD
            if line[31] != ' ':
                print( '><><><><><><><><><><')
                print( line )
                print( '><><><><><><><><><>< IGNORED')
                continue

            reference = line[:31].strip()
            if(len(reference)==0):
                continue #no reference

            part_value = line[32:47].strip()
            if len(part_value) == 0 :
                print('Empty part detected')
            if part_value in partValues:
                print('Duplicated ' + part_value + ' ignored')
                continue
            #print('->', part_value)

            if IsValidPartValue( part_value ): # CN, U, TP, B, etc..
                #component2cp[part_value] = reference
                t = part_value
                #print('part:', part_value, ' ref:', reference)
                if(part_value.startswith('U')) and (reference.startswith('STM32')):
                    if reference in target_STM32s: continue
                    # support multiple STM32 on board(s)
                    target_STM32s.append(reference)
                    STM32_part_values.append(part_value)
                    #print('====> Target MCU is ', target_STM32)
                # Here we will analyse the reference to make additional info from the MCU_Parts database
                dbaseInfo = dbaseDig(reference)
                DataBriefLine = dbaseDig4DataBrief(reference)
                if len(DataBriefLine) : # there is something to add
                    Databrief.append(DataBriefLine)
                t = t + ', // ' + reference + dbaseInfo + ' \r'
                part2ref[part_value] = reference
                hfilelines.append(t)

hfilelines.append('} component_reference_t;\r\r')

#for t in hfilelines:
#    print(t)

# here we have finished listing the component names worth of interest for the SW developper
#sys.exit()


    # we continue reading only if we read the component list AND we found the wire list tag
if wire_list_found == False:
    print('cannot find the wire list')
    sys.exit()

# Here we need to choose the target MCU

if len(target_STM32s) == 0:
    print('cannot find any STM32 target, abort program')
    print('the program will only generate the databrief')
    #sys.exit()
else:
    print('Choose the target STM32:')
    for i, STM32 in enumerate(target_STM32s):
        print(i,'=>', STM32, 'as', STM32_part_values[i])
    user_choice = int(input('Type Number index of chosen STM32 Target: '))
    if user_choice >= len(target_STM32s):
        print('wrong input! abort')
        sys.exit()
    target_STM32 = target_STM32s[user_choice]
    STM32_part_value = STM32_part_values[user_choice]
    print('Selected :', target_STM32, 'as', STM32_part_value )
    hfilelines.append('//// Target STM32: ' + target_STM32 + ' as ' + STM32_part_value + '\r\r')

#sys.exit()

#print(component2cp)

#SW-PUSH-CMS_KMR2_BLACK          B1             SWI_C&K_Y78B23110FP__ITT_KMR2
#00000000001111111111222222222233333333334444444444555555555566666666666
#01234567890123456789012345678901234567890123456789012345678901234567890
#  NODE  REFERENCE  PIN #   PIN NAME       PIN TYPE    PART VALUE
#[00218] USB_RENUMn
#        R1         2       2              PASSIVE     Resistor
#        U2         38      USB_RENUMn/PA15PASSIVE     STLINK-V2EC_Old

Net = ''
Net_name = ''
Reference = ''
Pin_name = ''
Pin_number = ''
FoundNets = list()
partValues = list()

###############################################################################
# THIS IS THE CORE CODE

class terminal_t:
    def __init__(self, line):

    #now we read the
#    def extract_valid_fields(line):
#  NODE  REFERENCE  PIN #   PIN NAME       PIN TYPE    PART VALUE
#        U1         M7      PE14           PASSIVE     STM32U385VGI6Q

        self.STM32Pin = '' # This remembers if there is an MCU Pin connected to this terminal
        node = ''
        nodeNb = '' # nodenb becomes a string -1 # result
        reference = ''
        pinNb = ''
        pinName = ''
        partValue = ''
        nodeName = ''
        result = 0 # no action
        #node = line[:8].strip()

#        SB24       2       2              PASSIVE     SB_ON

        #if (('[' in node) and (']' in node)): # it is a valid node
        if line[0] == '[':
            fragments = line.split()
            node = fragments[0].strip()

            node = node.replace('[','')
            node = node.replace(']','')
            node = node.strip()
            #nodenb becomes a string if node.isdigit():
                #nodenb becomes a string nodeNb = int(node)
            nodeNb = node

            #print('Debug >>>', node)
    #        print('====> node! ', node, nodeNb)

            nodeName = fragments[1].strip()
            nodeName = nodeName.replace('/', '_')
            nodeName = nodeName.replace('-', '_')
            nodeName = nodeName.replace(' ', '_')
            nodeName = nodeName.replace('.', '_') # Seb add 9 Feb 2024
            result = 1 # this is a node line

        else:
            reference = line[8:19].strip()
            pinNb = line[19:27].strip()
            pinName = line[27:42].strip()
            pinName = pinName.split('-')[0] # STM32 specific? C compatible name?
            pinName = pinName.split('/')[0] # STM32 specific? C compatible name?
            pinName = pinName.split(' ')[0] # STM32 specific? C compatible name?
            # C formating
            pinName = pinName.replace('#', 'n')
            pinName = pinName.replace('/', 'n')
            pinName = pinName.replace('\\', 'n')
            #print('***:',pinName)
            partValue = line[54:].strip()
            if IsValidPartValue( reference ): # CN, U, TP, B, etc..
                ## the target MCU must be referenced as U1 always !!!!!
                ##if      ('U1' in reference) and ('STM32' in partValue):
                if (reference == STM32_part_value) and (partValue == target_STM32):
                    #if(len(pinName) and (pinName[0]=='P')): # we consider this as valid port pin
                    if len(Format_MatlabSTM32PinNameFormat(pinName)):
                        self.STM32Pin = Format_MatlabSTM32PinNameFormat(pinName)
                        result = 3 # probable target main STM32 found
                    else:
                        result = -1 # this is not a SW programmable pin
                else:
                    result = 2 # part value of interest
            else:
#MB2095
#        SB1        1       1              PASSIVE     SB_ON
#MB1225
#        SB20       1       1              PASSIVE     Solder Bridge ON
                #if('SB' in reference) and ('ON' in partValue):
                if(reference.startswith('SB')) and ('ON' in partValue):
                    # 18 Apr 2024
                    if(reference in Force_SB_OFF):
                        print(reference,'as DNM')
                        result = 2 # normal device, no propagation
                    else:
                        result = 4 # recursive, need to recurse the search on the other side of the solder bridge...

        self.result = result
        self.nodeNb = nodeNb
        self.nodeName = nodeName
        self.reference = reference
        self.pinNb = pinNb
        self.pinName = pinName
        self.partValue = partValue

        return

print('testing functions')

start_addinglines = False
for line in lines:
    if '<<< Wire List >>>' in line: # we reached the wire list
        start_addinglines = True
        continue
    if start_addinglines == True:
        netlistlines.append(line)

#=============================================================================#
# Here we build all the contacts terminals we are going to dig through it.
# We read the wirelist top to bottom and fill the array of terminals
# Then we will scan it.

currentNodeNb = '' # nodenb becomes a string 0
currentNodeName = ''
terminals = list()

STM32_terminals = list()
floating_terminals = list()
processed_SB = list()


for line in netlistlines:
    t =  copy.deepcopy(terminal_t(line)) # we try to create in memory
    if(t.result<1): # no interest
        continue
    if(t.result==1): # this is a new node to apply to following terminals until a new node comes up sequentially
        currentNodeName = t.nodeName
        currentNodeNb = t.nodeNb
    else: # this is a valid terminal line, either it's an STM32 pin to start digging or a regular terminal
        t.nodeName = currentNodeName
        t.nodeNb = currentNodeNb
        print( 'res: ', t.result, ' nodeNb: ', t.nodeNb, ' NodeName: ', t.nodeName, ' ref:', t.reference, ' PinNb: ', t.pinNb, ' PinName: ', t.pinName, 'partValue: ', t.partValue)
        terminals.append(t)

        if t.result == 3: # MCU pin
            STM32_terminals.append(t)
        else:
            floating_terminals.append(t)


# at this point, only terminals with result 2,3,4+ are in the list
print('There are', len(terminals), 'valid terminals')
print('There are ', len(STM32_terminals), 'STM32 SW programmable pins')
print(' and' , len(floating_terminals), ' valid others')

#b = input('type a key to continue')
#dummy = input('Type to continue, a to abort')
#if dummy == 'a' : sys.exit

# The goal is to use a valid non STM32 (U1) terminal, find out which U1 pin it is connected to
# We could also use node name and link it to a U1 pin, when the node name make sense

# terminals is the array of component pin to a node (number and name)
# refIndex is the one pointed item of the array we want to analyse
# foundindex is
# excludeindexes contains all the pins already booked
# level is the max number of serial solder bridges before it bails.

# this function find all the pin or contact with the same nodenb in the array
# we need another function for the solder bridge. We need to find the other side of the solder bridge, get the nodenb and continue spreading
# same solder bridge name to find out

### New way

def FindBridgeOtherEndNode(terminals, t_ref, debug = True ):

    for t in terminals:

        if t.reference == t_ref.reference:
            if t.nodeNb != t_ref.nodeNb :
                if debug: print('bridge found:', t_ref.nodeNb, '>={', t_ref.reference, '}=>', t.nodeNb)
                return t
    if True: print('bridge other end missing!', t_ref.reference)
    return reference # nothing found, it's almost a bug loop back !

# nodeNames is a list of strings nodesIDs is a list of strings
def GetTerminalsByNodes(terminals, nodesIDs):

    answer = list()
    for t in terminals:
        if t.nodeNb in nodesIDs: # list of words
            answer.append(t)

    return answer # list of terminals linked to nodes names list


#        self.result = result
#        self.nodeNb = nodeNb
#        self.nodeName = nodeName
#        self.reference = reference
#        self.pinNb = pinNb
#        self.pinName = pinName
#        self.partValue = partValue

# provide the terminal list, one reference terminal which we get the nodeID and find all the attached terminals from it.
def PropagateFrom(terminals, start_terminal, debug = True):

    # get the initial node from provided starting terminal
    nodesIDs = [start_terminal.nodeNb] # the starting modes

    # find all the terminals sharing the same nodes
    linked_STM32_pins = list()

    another_round = True

    while(another_round):

        another_round = False

        connected_terminals = GetTerminalsByNodes(terminals, nodesIDs) # get all the terminals shareing the same node ID

        # analyse the terminals to find out how many MCU pins, how many solder bridges...
        for t in connected_terminals:

            # useless type
            if t.result <2: continue

            # regular component, dead end terminal, nothing to do
            if t.result == 2: # dead end part value
                continue # nothing to do anymore

            # this is an MCU pin
            if t.result == 3:
                if t.STM32Pin in linked_STM32_pins: continue
                linked_STM32_pins.append(t.STM32Pin)
                continue

            # this is a bridge to another node
            if t.result == 4:
                if t.reference in processed_SB:
                    continue # already used SB no return back !
                processed_SB.append(t.reference)
                expanding_terminal = FindBridgeOtherEndNode(terminals, t )
                if expanding_terminal == t:
                    print('bridge cut:', t)
                    sys.exit()
                # The new parameters
                nodesIDs.append(expanding_terminal.nodeNb)
                another_round = True # keep spreading to new nodes

    if len(linked_STM32_pins) == 0 :
        print(start_terminal, 'is not connected to a STM32 SW pin')
        sys.exit()

    if len(linked_STM32_pins) > 1 :
        print(start_terminal, 'is connected to 2 or more STM32 Pins')
        print(linked_STM32_pins)
        # here user should choose
        # for now we keep the first one

    if debug == True:
        print('MCU pin(s):', linked_STM32_pins, end = ' ')
        print('nodes linked:', nodesIDs )
        print()
#        if nodesIDs[0] == '00247_NU':
#            print('bug coming up !')
    return nodesIDs, linked_STM32_pins

def UpdateTerminals( terminals, STM32_terminals, debug = True ):
    # we will process each STM32 terminal, find all the nodes and MCU pins for each one

    for start_terminal in STM32_terminals :

        nodesIDs = list()

        nodesIDs, linked_STM32_pins = PropagateFrom(terminals, start_terminal)

        linked_STM32_pin = linked_STM32_pins[0] # we take the first found pin for now. Should find a better way

        # store the MCU pin field to all linked terminals
        for t in terminals :
            if t.nodeNb in nodesIDs :
                t.STM32Pin = linked_STM32_pin

def SearchAndConquer(terminals, STM32_terminals, hwirelines, Debug = True):

    UpdateTerminals( terminals, STM32_terminals )

    for t in terminals:
        ref = t.reference.strip()
        #print('>',ref,'<')
        pinname = t.pinName.strip()

        # here we prepare the header file data structure
        # We do not support multiple MCU pins connected to the same
        #==================== prepare the H code
        # t is result 2 (not an MCU point)
        #entry = '#define ' + t.reference + '_' + t.pinName + '\t\t'
        text = '#define ' + t.reference + '_' + t.pinNb# t.pinName
        entry = text.ljust(24) #new
        if not ('Net' in t.nodeName): # ? still needed ?
            comment = '\t// ' + t.nodeName + ' '

        PinName = t.STM32Pin.strip()
        if len(PinName) == 0 : continue # no MCU pin reaches this terminal

        #print('comment: '+ comment)
        if t.reference in part2ref.keys():
            hwirelines.append(entry + PinName + comment + '(' + part2ref[t.reference] + ') \r')
        else:
            hwirelines.append(entry + PinName + comment + ' \r')

### original way ##############################################################

SearchAndConquer(terminals, STM32_terminals, hwirelines)

#sys.exit()

        #=============== finish preparing the equivalences

hwirelines.sort() # sort alphabetically the #define list, per component codename (B1, U3, etc..)
hfilelines.extend(hwirelines)

print('generating the '+hfilename + '...')

hfilelines.append('\r#endif')

### Databrief added here BEGIN
hfilelines.append('\r')
hfilelines.append('/*\r')
hfilelines.append('Pre-Databrief: \r')
Databrief.sort()
for line in Databrief:
    hfilelines.append(line+'\r')

hfilelines.append('*/\r')
hfilelines.append('\r')
### Databrief added here END


with open(path+hfilename,'w') as h:
    h.writelines(hfilelines)
    h.close()
#    for lines in hfilelines:
#        h.write(lines)


print('*********************************************')
t_end = time.process_time()
print('Script time: {:.1f} sec'.format(t_end - t_start))
print('\rDone!')
