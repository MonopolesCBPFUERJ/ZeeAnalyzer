import subprocess
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from CRABClient.UserUtilities import config
from http.client import HTTPException
import datetime


# --- User options ---
eos_dir = "/store/user/srimanob/monopole/13TeV/Legacy-RECO-ZpToEE/2018-2250-ZpToEE-NoPU"
output_dir = "/store/user/tmenezes/July_f51_MC_2018/EOS/"
pset = "test_f51_cfg.py"


# --- Retrieve EOS ROOT files ---
def get_eos_root_files(eos_path):
    cmd = ["xrdfs", "root://eoscms.cern.ch", "ls", eos_path]
    try:
        eos_listing = subprocess.check_output(cmd, universal_newlines=True).splitlines()
    except subprocess.CalledProcessError as e:
        raise RuntimeError(f"Failed to list EOS directory {eos_path}: {e}")
    
    root_files = [
        f"root://eoscms.cern.ch/{line}" for line in eos_listing if line.endswith(".root")
    ]
    if not root_files:
        raise RuntimeError(f"No ROOT files found in {eos_path}")
    return root_files


# --- Prepare CRAB Config ---
def create_crab_config(files):
    crab_cfg = config()
    timestamp = datetime.datetime.now().strftime("%Y%m%d_%H%M%S")

    crab_cfg.General.requestName = f'f51_ZpToEE_UL18_EOS_{timestamp}'
    crab_cfg.General.workArea = f'crab_f51_ZpToEE_UL18_EOS'
    crab_cfg.General.transferOutputs = True
    crab_cfg.General.transferLogs = True

    crab_cfg.JobType.pluginName = 'Analysis'
    crab_cfg.JobType.psetName = pset
    crab_cfg.JobType.outputFiles = ['f51_tree.root']
    crab_cfg.JobType.allowUndistributedCMSSW = True

    crab_cfg.Data.userInputFiles = files
    crab_cfg.Data.splitting = 'FileBased'
    crab_cfg.Data.unitsPerJob = 1
    crab_cfg.Data.publication = False
    crab_cfg.Data.outputDatasetTag = 'f51_ZpToEE_UL18_EOS'
    crab_cfg.Data.outLFNDirBase = output_dir

    crab_cfg.Site.storageSite = 'T3_CH_CERNBOX'

    return crab_cfg


# --- Submit CRAB Job ---
def submit_crab_config(crab_cfg):
    try:
        crabCommand("submit", config=crab_cfg)
    except HTTPException as hte:
        print(f"HTTPException during submission: {hte.headers}")
    except ClientException as cle:
        print(f"ClientException during submission: {cle}")


# --- Main execution ---
if __name__ == "__main__":
    print(f"Retrieving ROOT files from: {eos_dir}")
    files = get_eos_root_files(eos_dir)
    print(f"Found {len(files)} ROOT files.")
    crab_cfg = create_crab_config(files)
    submit_crab_config(crab_cfg)

