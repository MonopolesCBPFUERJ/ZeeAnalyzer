import FWCore.ParameterSet.Config as cms                                                                                                                                                                                                                          

process = cms.Process("F51")

process.load("FWCore.MessageService.MessageLogger_cfi")
process.load("Configuration.StandardSequences.GeometryRecoDB_cff")
process.load("Configuration.StandardSequences.MagneticField_cff")
process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_cff")


from Configuration.AlCa.autoCond import autoCond
process.GlobalTag.globaltag = autoCond["run2_mc"]

process.maxEvents = cms.untracked.PSet(input=cms.untracked.int32(100))

process.source = cms.Source("PoolSource",
    fileNames=cms.untracked.vstring(
        #"root://cms-xrd-global.cern.ch//store/mc/RunIISummer20UL18RECO/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/AODSIM/106X_upgrade2018_realistic_v11_L1v1_ext1-v1/40000/5C633B18-7330-F843-934D-6AF8926D9190.root"
        "file:/eos/cms/store/user/srimanob/monopole/13TeV/Legacy-RECO-ZpToEE/2018-2250-ZpToEE-NoPU/RECO_2018_2250_9_ZpToEE_NoPU.root"   
 )
)

process.TFileService = cms.Service("TFileService",
    fileName = cms.string("f51_tree.root")
)

process.f51 = cms.EDAnalyzer("F51Analyzer")
process.p = cms.Path(process.f51)

