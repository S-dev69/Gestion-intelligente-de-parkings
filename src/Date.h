/**
 * @file Date.h
 * @brief Définition de la classe Date pour la gestion des dates.
 * 
 * Cette classe permet de manipuler des dates avec jour, mois et année.
 */

 #ifndef _Date
 #define _Date
 
 /**
  * @class Date
  * @brief Classe représentant une date avec jour, mois et année.
  */
 class Date {
 
     public :
         int jour;  ///< Jour de la date.
         int mois;  ///< Mois de la date.
         int annee; ///< Année de la date.
 
         /**
          * @brief Saisit une date entrée par l'utilisateur.
          * @post La date est initialisée avec les valeurs saisies.
          */
         void saisir();
 
         /**
          * @brief Affiche la date sous un format lisible.
          * @post La date est affichée sur la sortie standard.
          */
         void afficher() const;
 
         /**
          * @brief Constructeur par défaut de la classe Date.
          * @post Initialise une date par défaut.
          */
         Date();
 
         /**
          * @brief Destructeur de la classe Date.
          * @post Libère les ressources utilisées par la classe Date (aucune ici).
          */
         ~Date();

         void test_regression();
 };
 
 #endif // _Date
 
