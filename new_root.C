#include<iostream>
#include<TTree.h>
#include<TH1D.h>
#include<TCanvas.h>
#include<TMath.h>
#include<vector>
#include<memory>
using namespace std;
 void new_root(){
 	TFile *f =new TFile("/home/project/output5.root");
	if (!f || f->IsZombie()) {
    		std::cerr << "File could not be opened!" << std::endl;
    		return;
}

	TTree* tree = (TTree*)f->Get("Events");
	if (!tree) {
    		std::cerr << "Tree 'tree' not found in file!" << std::endl;
    		return;
}
 	
 	std::vector<int> *pid = 0;
 	std::vector<float> *px = 0;
 	std::vector<float> *py = 0;
 	std::vector<float> *pz = 0;
 	std::vector<float> *mass = 0;
 	std::vector<float> *x = 0;
 	std::vector<float> *y = 0;
 	std::vector<float> *z = 0;
 	std::vector<float> *t = 0;
 	
 	tree->SetBranchAddress("pid", &pid);
 	tree->SetBranchAddress("px", &px);
 	tree->SetBranchAddress("py", &py);
 	tree->SetBranchAddress("pz", &pz);
 	tree->SetBranchAddress("mass", &mass);
 	tree->SetBranchAddress("x", &x);
 	tree->SetBranchAddress("y", &y);
 	tree->SetBranchAddress("z", &z);
 	tree->SetBranchAddress("t", &t);
 	
 	vector<float> pt,eta,phi;
 	
 	TFile *fout = new TFile("output5_kin.root","RECREATE");
 	TTree *newTree = tree->CloneTree(0); //clone structure without entries
 	newTree->SetName("MyNewTree");
 	
 	//create new branches
 	newTree->Branch("pt",&pt);
 	newTree->Branch("eta",&eta);
 	newTree->Branch("phi",&phi);
 	
 	Long64_t nEntries = tree->GetEntries();
 	for(Long64_t i=0; i<nEntries; ++i){
 		tree->GetEntry(i);
 		
 		pt.clear();
 		eta.clear();
 		phi.clear();
 		
 		for(size_t j=0; j< px->size(); ++j){
 			double pxj = (*px)[j];
 			double pyj = (*py)[j];
 			double pzj = (*pz)[j];
 			
 			double ptj = sqrt((pxj*pxj)+(pyj*pyj));
 			double pj = sqrt((pxj*pxj)+(pyj*pyj)+(pzj*pzj));
 			
 		if (pj == fabs(pzj)) continue;
 		
 		double theta = acos(pzj/pj);
 		
 		double etaj = -log(tan(theta/2.0));
 		
 		double phij = atan2(pyj,pxj);
 		
 		pt.push_back(ptj);
 		eta.push_back(etaj);
 		phi.push_back(phij);
 		
 		}
 		newTree->Fill();
 		
 	}
 	
 	newTree->Write();
 	fout->Close();
 	f->Close();
 }
 			
