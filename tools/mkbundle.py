"""mkbundle.py OUT CORE FRAMES [TRACK] [EXTRA GAME ARGS]: 0.13's jsdos exe and assets as a harness bundle"""
import sys,os
sys.path.insert(0,os.path.expanduser('~/fury/hdrv/py')); sys.dont_write_bytecode=True
import jsdos
out,core,frames=sys.argv[1],sys.argv[2],int(sys.argv[3]); track=(sys.argv[4] if len(sys.argv)>4 else '') or None
root=os.path.expanduser('~/fury/.worktrees/airtime0130b5')
jsdos.bundle(root,out,track=track,frames=frames,game_args=' '.join(['--uncapped','--showfps=0']+sys.argv[5:]),core=core,target='jsdos',conf='[render];doublescan=false')
