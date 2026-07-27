#include "FWCore/Framework/interface/EDAnalyzer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"

#include "DataFormats/EgammaCandidates/interface/GsfElectron.h"
#include "DataFormats/EcalRecHit/interface/EcalRecHitCollections.h"
#include "RecoEcal/EgammaCoreTools/interface/EcalClusterTools.h"

#include "Geometry/CaloTopology/interface/CaloTopology.h"
#include "Geometry/Records/interface/CaloTopologyRecord.h"
#include "Geometry/CaloGeometry/interface/CaloGeometry.h"
#include "Geometry/Records/interface/CaloGeometryRecord.h"

#include "TTree.h"
#include "Math/Vector4D.h"

#include <cmath>
#include <vector>

#include "DataFormats/DetId/interface/DetId.h"
#include "DataFormats/EcalDetId/interface/EBDetId.h"
#include "DataFormats/EcalDetId/interface/EEDetId.h"
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "FWCore/Utilities/interface/EDGetToken.h"
#include "DataFormats/Math/interface/deltaPhi.h"

class F51Analyzer : public edm::EDAnalyzer {
public:
  explicit F51Analyzer(const edm::ParameterSet&);
  ~F51Analyzer() override {}

  void analyze(const edm::Event&, const edm::EventSetup&) override;
  void beginJob() override;

private:
  edm::EDGetTokenT<reco::GsfElectronCollection> electronToken_;
  edm::EDGetTokenT<EcalRecHitCollection> ebRecHitToken_;
  edm::EDGetTokenT<EcalRecHitCollection> eeRecHitToken_;
  edm::EDGetTokenT<reco::GenParticleCollection> genToken_;

  float e5x5_, e51_, f51_, pt_, eta_, z_mass_, e9x9_;
  float ecalIso03_, ecalIso04_, relEcalIso03_, relEcalIso04_;
  float hcalIso03_, hcalIso04_, hcalIso03Depth1_, hcalIso03Depth2_, hcalIso04Depth1_, hcalIso04Depth2_, relHcalIso03_, relHcalIso04_;
  bool isSeedSaturated_;
  bool isData_;
  float gen_pt_, gen_eta_, gen_phi_, gen_energy_, gen_et_;
  bool gen_matched_;

  TTree *tree_all_, *tree_EB_, *tree_EE_;
  TTree *tree_eb_rechits_, *tree_ee_rechits_;

  std::vector<float> recHit_energy_, recHit_time_, recHit_eta_, recHit_phi_;
  std::vector<bool> recHit_isSaturated_, recHit_isOutOfTime_, recHit_hasSwitchToGain1_;
  std::vector<bool> recHit_isDead_, recHit_isGood_, recHit_isKilled_;
};

F51Analyzer::F51Analyzer(const edm::ParameterSet&) {
  electronToken_ = consumes<reco::GsfElectronCollection>(edm::InputTag("gedGsfElectrons"));
  ebRecHitToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEcalRecHitsEB"));
  eeRecHitToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEcalRecHitsEE"));
  genToken_ = consumes<reco::GenParticleCollection>(edm::InputTag("genParticles"));
}

void F51Analyzer::beginJob() {
  edm::Service<TFileService> fs;

tree_all_ = fs->make<TTree>("f51Tree_all", "All electrons");
tree_EB_  = fs->make<TTree>("f51Tree_EB", "EB electrons");
tree_EE_  = fs->make<TTree>("f51Tree_EE", "EE electrons");

for (auto* tree : {tree_all_, tree_EB_, tree_EE_}) {
  tree->Branch("e5x5", &e5x5_, "e5x5/F");
  tree->Branch("e9x9", &e9x9_, "e9x9/F");  
  tree->Branch("e51", &e51_, "e51/F");
  tree->Branch("f51", &f51_, "f51/F");
  tree->Branch("pt", &pt_, "pt/F");
  tree->Branch("eta", &eta_, "eta/F");
  tree->Branch("z_mass", &z_mass_, "z_mass/F");
  tree->Branch("isSeedSaturated", &isSeedSaturated_, "isSeedSaturated/O");
  tree->Branch("isData", &isData_, "isData/O");
  tree->Branch("hcalIso03", &hcalIso03_, "hcalIso03/F");
  tree->Branch("hcalIso04", &hcalIso04_, "hcalIso04/F");
  tree->Branch("hcalIso03Depth1", &hcalIso03Depth1_, "hcalIso03Depth1/F"); 
  tree->Branch("hcalIso03Depth2", &hcalIso03Depth2_, "hcalIso03Depth2/F"); 
  tree->Branch("hcalIso04Depth1", &hcalIso04Depth1_, "hcalIso04Depth1/F"); 
  tree->Branch("hcalIso04Depth2", &hcalIso04Depth2_, "hcalIso04Depth2/F"); 
  tree->Branch("relHcalIso03", &relHcalIso03_, "relHcalIso03/F"); 
  tree->Branch("relHcalIso04", &relHcalIso04_, "relHcalIso04/F");
  tree->Branch("ecalIso03", &ecalIso03_, "ecalIso03/F");
  tree->Branch("ecalIso04", &ecalIso04_, "ecalIso04/F");
  tree->Branch("relEcalIso03", &relEcalIso03_, "relEcalIso03/F");
  tree->Branch("relEcalIso04", &relEcalIso04_, "relEcalIso04/F");
  tree->Branch("gen_pt", &gen_pt_, "gen_pt/F");
  tree->Branch("gen_eta", &gen_eta_, "gen_eta/F");
  tree->Branch("gen_phi", &gen_phi_, "gen_phi/F");
  tree->Branch("gen_energy", &gen_energy_, "gen_energy/F");
  tree->Branch("gen_et", &gen_et_, "gen_et/F");
  tree->Branch("gen_matched", &gen_matched_, "gen_matched/O");
}
  

  tree_eb_rechits_ = fs->make<TTree>("EBRecHits", "ECAL Barrel RecHits");
  tree_ee_rechits_ = fs->make<TTree>("EERecHits", "ECAL Endcap RecHits");

  for (TTree* tree : {tree_eb_rechits_, tree_ee_rechits_}) {
    tree->Branch("energy", &recHit_energy_);
    tree->Branch("time", &recHit_time_);
    tree->Branch("eta", &recHit_eta_);
    tree->Branch("phi", &recHit_phi_);
    tree->Branch("isSaturated", &recHit_isSaturated_);
    tree->Branch("isOutOfTime", &recHit_isOutOfTime_);
    tree->Branch("hasSwitchToGain1", &recHit_hasSwitchToGain1_);
    tree->Branch("isDead", &recHit_isDead_);
    tree->Branch("isGood", &recHit_isGood_);
    tree->Branch("isKilled", &recHit_isKilled_);
  }
}

void F51Analyzer::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup) {
  edm::Handle<reco::GsfElectronCollection> electrons;
  iEvent.getByToken(electronToken_, electrons);

  edm::Handle<EcalRecHitCollection> ebRecHits;
  iEvent.getByToken(ebRecHitToken_, ebRecHits);

  edm::Handle<EcalRecHitCollection> eeRecHits;
  iEvent.getByToken(eeRecHitToken_, eeRecHits);

  // Generator-level products are available only in simulation.
  // Never request genParticles for collision data, otherwise CMSSW throws
  // ProductNotFound before the event can be analyzed.
  isData_ = iEvent.isRealData();

  edm::Handle<reco::GenParticleCollection> genParticles;
  std::vector<const reco::GenParticle*> genElectrons;

  if (!isData_) {
    iEvent.getByToken(genToken_, genParticles);

    for (const auto& p : *genParticles) {
      if (std::abs(p.pdgId()) == 11 &&
          p.status() == 1 &&
          p.isPromptFinalState()) {
        genElectrons.push_back(&p);
      }
    }
  }

  edm::ESHandle<CaloTopology> topologyHandle;
  iSetup.get<CaloTopologyRecord>().get(topologyHandle);
  const CaloTopology* topology = topologyHandle.product();

  edm::ESHandle<CaloGeometry> geometryHandle;
  iSetup.get<CaloGeometryRecord>().get(geometryHandle);
  const CaloGeometry* geometry = geometryHandle.product();

  std::vector<const reco::GsfElectron*> selectedElectrons;
  for (const auto& ele : *electrons) {
    if (ele.pt() > 25.0 && std::abs(ele.eta()) < 2.5)
      selectedElectrons.push_back(&ele);
  }

  for (size_t i = 0; i < selectedElectrons.size(); ++i) {
    for (size_t j = i + 1; j < selectedElectrons.size(); ++j) {
      const auto* ele1 = selectedElectrons[i];
      const auto* ele2 = selectedElectrons[j];
      if (ele1->charge() * ele2->charge() >= 0) continue;

      math::PtEtaPhiMLorentzVector p4_1(ele1->pt(), ele1->eta(), ele1->phi(), 0.000511);
      math::PtEtaPhiMLorentzVector p4_2(ele2->pt(), ele2->eta(), ele2->phi(), 0.000511);
      double mass = (p4_1 + p4_2).mass();
      //if (mass < 80.0 || mass > 100.0) continue;
      //if (mass > 10.0) continue;

      z_mass_ = mass;

      for (const auto* ele : {ele1, ele2}) {
        pt_ = ele->pt();
        eta_ = ele->eta();
        hcalIso03_ = ele->dr03HcalTowerSumEt();
        hcalIso04_ = ele->dr04HcalTowerSumEt();
        // Run-2 effective HCAL depth contributions.
        hcalIso03Depth1_ = ele->dr03HcalDepth1TowerSumEt(); 
        hcalIso03Depth2_ = ele->dr03HcalDepth2TowerSumEt(); 
        hcalIso04Depth1_ = ele->dr04HcalDepth1TowerSumEt(); 
        hcalIso04Depth2_ = ele->dr04HcalDepth2TowerSumEt();
        //Relative isolation, useful when comparing electrons across a broad transverse-momentum range.
        relHcalIso03_ = (pt_ > 0.f) ? hcalIso03_ / pt_ : -1.f;
        relHcalIso04_ = (pt_ > 0.f) ? hcalIso04_ / pt_ : -1.f;
        ecalIso03_ = ele->dr03EcalRecHitSumEt();
        ecalIso04_ = ele->dr04EcalRecHitSumEt();
        relEcalIso03_ = (pt_ > 0.) ? ecalIso03_ / pt_ : -1.;
        relEcalIso04_ = (pt_ > 0.) ? ecalIso04_ / pt_ : -1.;
        isSeedSaturated_ = false;
        gen_matched_ = false;
        gen_pt_ = gen_eta_ = gen_phi_ = gen_energy_ = gen_et_ = -999.f;

        int region = (std::abs(eta_) < 1.4442) ? 0 :
                     (std::abs(eta_) > 1.566 && std::abs(eta_) < 2.5) ? 1 : -1;
        if (region < 0) continue;

        if (!ele->superCluster().isNonnull() || !ele->superCluster()->seed().isNonnull()) continue;
        const reco::CaloClusterPtr& seed = ele->superCluster()->seed();
        DetId seedId = seed->seed();

        const EcalRecHitCollection* recHits = (region == 0) ? ebRecHits.product() : eeRecHits.product();
        auto seedHitIt = recHits->find(seedId);
        if (seedHitIt != recHits->end())
          isSeedSaturated_ = seedHitIt->checkFlag(EcalRecHit::kSaturated);

        e5x5_ = EcalClusterTools::e5x5(*seed, recHits, topology);
        e51_  = EcalClusterTools::e5x1(*seed, recHits, topology);
        if (e5x5_ <= 0 || e51_ <= 0) continue;
        f51_ = e51_ / e5x5_;

        e9x9_ = 0;

        if (region == 0 && seedId.subdetId() == EcalBarrel) {
          EBDetId eb(seedId);
          int seedIeta = eb.ieta();
          int seedIphi = eb.iphi();
        
          for (int di = -4; di <= 4; ++di) {
            for (int dj = -4; dj <= 4; ++dj) {
              int ieta = seedIeta + di;
              int iphi = seedIphi + dj;
              if (iphi < 1) iphi += 360;
              if (iphi > 360) iphi -= 360;
              if (ieta < -85 || ieta > 85 || ieta == 0) continue;
        
              EBDetId id(ieta, iphi);
              auto it = recHits->find(id);
              if (it != recHits->end()) {
                e9x9_ += it->energy();
              }
            }
          }
        }
        
        else if (region == 1 && seedId.subdetId() == EcalEndcap) {
          EEDetId ee(seedId);
          int seedIx = ee.ix();
          int seedIy = ee.iy();
          int iz = ee.zside();
        
          for (int dx = -4; dx <= 4; ++dx) {
            for (int dy = -4; dy <= 4; ++dy) {
              int ix = seedIx + dx;
              int iy = seedIy + dy;
              if (ix < 1 || ix > 100 || iy < 1 || iy > 100) continue;
        
              EEDetId id(ix, iy, iz);
              auto it = recHits->find(id);
              if (it != recHits->end()) {
                e9x9_ += it->energy();
              }
            }
          }
        }



        // Match to a prompt final-state generator electron in MC.
        // On data the GEN branches retain their sentinel values and
        // gen_matched is false.
        if (!isData_) {
          float minDR = 0.1f;
          for (const auto* gen : genElectrons) {
            const float dEta = eta_ - gen->eta();
            const float dPhi = reco::deltaPhi(ele->phi(), gen->phi());
            const float dR = std::sqrt(dEta * dEta + dPhi * dPhi);

            if (dR < minDR) {
              gen_pt_ = gen->pt();
              gen_eta_ = gen->eta();
              gen_phi_ = gen->phi();
              gen_energy_ = gen->energy();
              gen_et_ = gen->et();
              gen_matched_ = true;
              minDR = dR;
            }
          }
        }

        tree_all_->Fill();
        if (region == 0) tree_EB_->Fill();
        else             tree_EE_->Fill();
      }
    }
  }

  auto fillRecHitTree = [&](const EcalRecHitCollection& hits, TTree* tree) {
    recHit_energy_.clear(); recHit_time_.clear(); recHit_eta_.clear(); recHit_phi_.clear();
    recHit_isSaturated_.clear(); recHit_isOutOfTime_.clear(); recHit_hasSwitchToGain1_.clear();
    recHit_isDead_.clear(); recHit_isGood_.clear(); recHit_isKilled_.clear();

    for (const auto& hit : hits) {
      auto geom = geometry->getGeometry(hit.id());
      if (!geom) continue;
      const auto& pos = geom->getPosition();

      recHit_energy_.push_back(hit.energy());
      recHit_time_.push_back(hit.time());
      recHit_eta_.push_back(pos.eta());
      recHit_phi_.push_back(pos.phi());
      recHit_isSaturated_.push_back(hit.checkFlag(EcalRecHit::kSaturated));
      recHit_isOutOfTime_.push_back(hit.checkFlag(EcalRecHit::kOutOfTime));
      recHit_hasSwitchToGain1_.push_back(hit.checkFlag(EcalRecHit::kHasSwitchToGain1));
      recHit_isDead_.push_back(hit.checkFlag(EcalRecHit::kDead));
      recHit_isGood_.push_back(hit.checkFlag(EcalRecHit::kGood));
      recHit_isKilled_.push_back(hit.checkFlag(EcalRecHit::kKilled));
    }

    tree->Fill();
  };

  fillRecHitTree(*ebRecHits, tree_eb_rechits_);
  fillRecHitTree(*eeRecHits, tree_ee_rechits_);
}

#include "FWCore/Framework/interface/MakerMacros.h"
DEFINE_FWK_MODULE(F51Analyzer);

