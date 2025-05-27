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

#include "TTree.h"
#include "TH1F.h"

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

  // Output variables
  float e5x5_, e51_, f51_, pt_, eta_, z_mass_;

  // Separate trees
  TTree *tree_all_, *tree_EB_, *tree_EE_;

  // Histograms
  TH1F *h_f51_EB_, *h_f51_EE_, *h_f51_all_;
  TH1F *h_e5x5_EB_, *h_e5x5_EE_, *h_e5x5_all_;
  TH1F *h_e51_EB_, *h_e51_EE_, *h_e51_all_;
  TH1F *h_pt_EB_, *h_pt_EE_, *h_pt_all_;
  TH1F *h_eta_EB_, *h_eta_EE_, *h_eta_all_;
  TH1F *h_z_mass_;
};

F51Analyzer::F51Analyzer(const edm::ParameterSet& iConfig) {
  electronToken_ = consumes<reco::GsfElectronCollection>(edm::InputTag("gedGsfElectrons"));
  ebRecHitToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEcalRecHitsEB"));
  eeRecHitToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEcalRecHitsEE"));
}

void F51Analyzer::beginJob() {
  edm::Service<TFileService> fs;

  // Trees
  tree_all_ = fs->make<TTree>("f51Tree_all", "All electrons (EB + EE)");
  tree_EB_  = fs->make<TTree>("f51Tree_EB",  "EB electrons only");
  tree_EE_  = fs->make<TTree>("f51Tree_EE",  "EE electrons only");

  for (auto* tree : {tree_all_, tree_EB_, tree_EE_}) {
    tree->Branch("e5x5",   &e5x5_,   "e5x5/F");
    tree->Branch("e51",    &e51_,    "e51/F");
    tree->Branch("f51",    &f51_,    "f51/F");
    tree->Branch("pt",     &pt_,     "pt/F");
    tree->Branch("eta",    &eta_,    "eta/F");
    tree->Branch("z_mass", &z_mass_, "z_mass/F");
  }

  // Histograms
  h_f51_EB_  = fs->make<TH1F>("h_f51_EB",  "f51 (EB);f_{51};Events", 100, 0, 1.2);
  h_f51_EE_  = fs->make<TH1F>("h_f51_EE",  "f51 (EE);f_{51};Events", 100, 0, 1.2);
  h_f51_all_ = fs->make<TH1F>("h_f51_all", "f51 (All);f_{51};Events", 100, 0, 1.2);

  h_e5x5_EB_  = fs->make<TH1F>("h_e5x5_EB",  "e5x5 (EB);E_{5x5} [GeV];Events", 100, 0, 250);
  h_e5x5_EE_  = fs->make<TH1F>("h_e5x5_EE",  "e5x5 (EE);E_{5x5} [GeV];Events", 100, 0, 500);
  h_e5x5_all_ = fs->make<TH1F>("h_e5x5_all", "e5x5 (All);E_{5x5} [GeV];Events", 100, 0, 500);

  h_e51_EB_  = fs->make<TH1F>("h_e51_EB",  "e5x1 (EB);E_{5x1} [GeV];Events", 100, 0, 250);
  h_e51_EE_  = fs->make<TH1F>("h_e51_EE",  "e5x1 (EE);E_{5x1} [GeV];Events", 100, 0, 500);
  h_e51_all_ = fs->make<TH1F>("h_e51_all", "e5x1 (All);E_{5x1} [GeV];Events", 100, 0, 500);

  h_pt_EB_  = fs->make<TH1F>("h_pt_EB",  "Electron pT (EB);p_{T} [GeV];Events", 100, 0, 500);
  h_pt_EE_  = fs->make<TH1F>("h_pt_EE",  "Electron pT (EE);p_{T} [GeV];Events", 100, 0, 500);
  h_pt_all_ = fs->make<TH1F>("h_pt_all", "Electron pT (All);p_{T} [GeV];Events", 100, 0, 500);

  h_eta_EB_  = fs->make<TH1F>("h_eta_EB",  "Electron #eta (EB);#eta;Events", 100, -4.0, 4.0);
  h_eta_EE_  = fs->make<TH1F>("h_eta_EE",  "Electron #eta (EE);#eta;Events", 100, -4.0, 4.0);
  h_eta_all_ = fs->make<TH1F>("h_eta_all", "Electron #eta (All);#eta;Events", 100, -4.0, 4.0);

  h_z_mass_ = fs->make<TH1F>("h_z_mass", "Z mass;m_{ee} [GeV];Events", 60, 60, 120);
}

void F51Analyzer::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup) {
  edm::Handle<reco::GsfElectronCollection> electrons;
  iEvent.getByToken(electronToken_, electrons);

  edm::Handle<EcalRecHitCollection> ebRecHits;
  iEvent.getByToken(ebRecHitToken_, ebRecHits);

  edm::Handle<EcalRecHitCollection> eeRecHits;
  iEvent.getByToken(eeRecHitToken_, eeRecHits);

  edm::ESHandle<CaloTopology> topologyHandle;
  iSetup.get<CaloTopologyRecord>().get(topologyHandle);
  const CaloTopology* topology = topologyHandle.product();

  std::vector<const reco::GsfElectron*> selectedElectrons;
  for (const auto& ele : *electrons) {
    if (ele.pt() > 25.0 && std::abs(ele.eta()) < 2.5) {
      selectedElectrons.push_back(&ele);
    }
  }

  for (size_t i = 0; i < selectedElectrons.size(); ++i) {
    for (size_t j = i + 1; j < selectedElectrons.size(); ++j) {
      const reco::GsfElectron* ele1 = selectedElectrons[i];
      const reco::GsfElectron* ele2 = selectedElectrons[j];
      if (ele1->charge() * ele2->charge() >= 0) continue;

      math::PtEtaPhiMLorentzVector p4_1(ele1->pt(), ele1->eta(), ele1->phi(), 0.000511);
      math::PtEtaPhiMLorentzVector p4_2(ele2->pt(), ele2->eta(), ele2->phi(), 0.000511);
      double mass = (p4_1 + p4_2).mass();
      if (mass < 80.0 || mass > 100.0) continue;

      z_mass_ = mass;
      h_z_mass_->Fill(z_mass_);

      for (const auto* ele : {ele1, ele2}) {
        pt_ = ele->pt();
        eta_ = ele->eta();
        int region = -1;

        if (std::abs(eta_) < 1.4442) region = 0;
        else if (std::abs(eta_) > 1.566 && std::abs(eta_) < 2.5) region = 1;
        else continue;

        if (!ele->superCluster().isNonnull() || !ele->superCluster()->seed().isNonnull()) continue;

        const reco::CaloClusterPtr& seed = ele->superCluster()->seed();
        DetId seedId = seed->seed();

        const EcalRecHitCollection* recHits = nullptr;
        if (region == 0 && seedId.subdetId() == EcalBarrel)
          recHits = ebRecHits.product();
        else if (region == 1 && seedId.subdetId() == EcalEndcap)
          recHits = eeRecHits.product();
        else
          continue;

        e5x5_ = EcalClusterTools::e5x5(*seed, recHits, topology);
        e51_  = EcalClusterTools::e5x1(*seed, recHits, topology);
        if (e5x5_ <= 0 || e51_ <= 0) continue;

        f51_ = e51_ / e5x5_;

        // Fill trees
        tree_all_->Fill();
        if (region == 0) tree_EB_->Fill();
        if (region == 1) tree_EE_->Fill();

        // Fill histograms
        h_f51_all_->Fill(f51_);
        h_e5x5_all_->Fill(e5x5_);
        h_e51_all_->Fill(e51_);
        h_pt_all_->Fill(pt_);
        h_eta_all_->Fill(eta_);

        if (region == 0) {
          h_f51_EB_->Fill(f51_);
          h_e5x5_EB_->Fill(e5x5_);
          h_e51_EB_->Fill(e51_);
          h_pt_EB_->Fill(pt_);
          h_eta_EB_->Fill(eta_);
        } else if (region == 1) {
          h_f51_EE_->Fill(f51_);
          h_e5x5_EE_->Fill(e5x5_);
          h_e51_EE_->Fill(e51_);
          h_pt_EE_->Fill(pt_);
          h_eta_EE_->Fill(eta_);
        }
      }
    }
  }
}

#include "FWCore/Framework/interface/MakerMacros.h"
DEFINE_FWK_MODULE(F51Analyzer);
