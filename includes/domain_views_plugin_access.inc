<?php

/**
 * @file
 * Domain Views plugin that restricts View display based on the current domain.
 */

/**
 * Access plugin that limits a display to selected domains.
 *
 * Optional strict and membership rules use the node grants from Domain Access,
 * as altered by hook_node_grants_alter().
 */
class domain_views_plugin_access extends views_plugin_access {
  function access($account) {
    return domain_views_access(array_filter($this->options['domains']), $this->options['domain_strict'], $this->options['domain_member'], $account);
  }

  /**
   * Overrides views_plugin_access::get_access_callback().
   *
   * Page displays treat integer arguments as positions in the path and
   * replace them with that part of the path, so the options are passed as
   * booleans.
   */
  function get_access_callback() {
    return array('domain_views_access', array(array_filter($this->options['domains']), (bool) $this->options['domain_strict'], (bool) $this->options['domain_member']));
  }

  function summary_title() {
    return t('Domains');
  }

  function option_definition() {
    $options = parent::option_definition();

    // Views merges saved array options into their defaults. A select list
    // saves only the selected domains, so a default domain here would always
    // be added back. The options form preselects the default domain instead.
    $options['domains'] = array('default' => array());
    $options['domain_strict'] = array('default' => FALSE);
    $options['domain_member'] = array('default' => FALSE);

    return $options;
  }

  function options_form(&$form, &$form_state) {
    $domains = domain_domains();
    $options = array();
    $format = domain_select_format();
    foreach ($domains as $domain) {
      // The domain must be valid.
      if ($domain['valid'] || user_access('access inactive domains')) {
        // Filter checkboxes but not select lists.
        $options[$domain['domain_id']] = empty($format)?check_plain($domain['sitename']) : $domain['sitename'];
      }
    }
    $form['domains'] = array(
      '#type' => empty($format) ? 'checkboxes' : 'select',
      '#multiple' => TRUE,
      '#options' => $options,
      '#title' => t('Domains'),
      '#default_value' => empty($this->options['domains']) ? array(domain_default_id()) : $this->options['domains'],
      '#description' => t('This display will only be available on the selected domains. Note that users with "access all views" can see any view, regardless of other permissions.'),
    );
    if ($format) {
      $form['domains']['#multiple'] = TRUE;
      $form['domains']['#size'] = count($options) > 10 ? 10 : count($options);
    }
    $form['domain_strict'] = array(
      '#type' => 'checkbox',
      '#title' => t('Use strict access control'),
      '#default_value' => $this->options['domain_strict'],
      '#description' => t('If checked, the user must be able to access the domain being viewed.'),
    );
    $form['domain_member'] = array(
      '#type' => 'checkbox',
      '#title' => t('Require domain membership'),
      '#default_value' => $this->options['domain_member'],
      '#description' => t('If checked, the user must be a member of the domain being viewed.'),
    );
  }
}
